#include "RectangleCollider.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

#include "globals.h"


RectangleCollider::RectangleCollider(Vector2d size, Vector2d pos, PhysicsObject *physics_object, float bounciness, float friction, float rotation)
    : size(size), pos(pos), rotation(rotation), physicsObject(physics_object), bounciness(bounciness), friction(friction) {
    if (physicsObject == nullptr) {
        ownedPhysicsObject = std::make_unique<PhysicsObject>(pos.x, pos.y, 1, false);
        ownedPhysicsObject->setRotation(rotation);
        physicsObject = ownedPhysicsObject.get();
    }
    const float width = size.x * 2, height = size.y * 2;
    physicsObject->setInertia(physicsObject->getMass() * (width * width + height * height) / 12.0f);
}

RectangleCollider::RectangleCollider(Vector2d size, Vector2d pos, float bounciness, float friction, float rotation)
    : RectangleCollider(size, pos, nullptr, bounciness, friction, rotation) {
}

void RectangleCollider::syncFromPhysics() {
    pos = physicsObject->getPos();
    rotation = physicsObject->getRotation();
}

// colliders closer than this (in pixels) count as touching, so resting contacts don't flicker on and off
static constexpr float contactTolerance = 0.5f;

/**
 * one point where two physics objects touch, normal points from second toward first
 */
struct Contact {
    PhysicsObject *first;
    PhysicsObject *second;
    Vector2d firstOffset;
    Vector2d secondOffset;
    Vector2d normal;
    float targetSpeed;
    float friction;
    float normalTotal;
    float frictionTotal;
};

static void project(const std::array<Vector2d, 4> &corners, const Vector2d axis, float &min, float &max) {
    min = max = corners[0].dot(axis);
    for (const Vector2d &corner : corners) {
        min = std::min(min, corner.dot(axis));
        max = std::max(max, corner.dot(axis));
    }
}

// trims a segment to the part between minValue and maxValue along axis, false if none of it is
static bool clipSegment(Vector2d &start, Vector2d &end, const Vector2d axis, const float minValue, const float maxValue) {
    const float startValue = start.dot(axis);
    const float endValue = end.dot(axis);
    if (std::max(startValue, endValue) < minValue || std::min(startValue, endValue) > maxValue) {
        return false;
    }
    if (std::fabs(endValue - startValue) < 1e-6f) {
        return true;
    }

    const Vector2d originalStart = start;
    const Vector2d segment = end.subtract(start);
    auto pointClampedToRange = [&](const float value) {
        const float clamped = std::max(minValue, std::min(value, maxValue));
        return originalStart.add(segment.scale((clamped - startValue) / (endValue - startValue)));
    };
    start = pointClampedToRange(startValue);
    end = pointClampedToRange(endValue);
    return true;
}

// how fast first is moving away from second along direction, at the contact point
static float relativeSpeed(const PhysicsObject *first, const PhysicsObject *second, const Vector2d firstOffset, const Vector2d secondOffset, const Vector2d direction) {
    return first->getPointVelocity(firstOffset).subtract(second->getPointVelocity(secondOffset)).dot(direction);
}

// pushes the relative speed along direction toward targetSpeed, keeping this contact's running total between minTotal and maxTotal
static void applyClampedImpulse(PhysicsObject *first, PhysicsObject *second, const Vector2d firstOffset, const Vector2d secondOffset,
                                const Vector2d direction, const float targetSpeed, float &totalImpulse, const float minTotal, const float maxTotal) {
    const float firstLever = firstOffset.cross(direction);
    const float secondLever = secondOffset.cross(direction);
    const float inverseEffectiveMass = first->getInverseMass() + second->getInverseMass()
                                       + firstLever * firstLever * first->getInverseInertia()
                                       + secondLever * secondLever * second->getInverseInertia();
    const float speed = relativeSpeed(first, second, firstOffset, secondOffset, direction);

    const float previousTotal = totalImpulse;
    totalImpulse = std::max(minTotal, std::min(previousTotal + (targetSpeed - speed) / inverseEffectiveMass, maxTotal));
    const Vector2d impulse = direction.scale(totalImpulse - previousTotal);
    first->applyImpulse(impulse, firstOffset);
    second->applyImpulse(impulse.inverse(), secondOffset);
}

void RectangleCollider::solveAllCollisions() {
    for (auto &collider : collidersListGlobal) {
        collider->syncFromPhysics();
    }

    // find every contact in the world, checking each pair only once, contacts are grouped by the pair they belong to
    constexpr float restThreshold = GRAVITY_CONSTANT * 6;
    std::vector<std::vector<Contact>> contactsPerPair;
    std::vector<std::pair<RectangleCollider *, RectangleCollider *>> collidingPairs;
    for (int firstIndex = 0; firstIndex < collidersListGlobal.size(); ++firstIndex) {
        for (int secondIndex = firstIndex + 1; secondIndex < collidersListGlobal.size(); ++secondIndex) {
            RectangleCollider *first = collidersListGlobal[firstIndex].get();
            RectangleCollider *second = collidersListGlobal[secondIndex].get();

            // two things that can't move never need to collide
            if (!first->physicsObject->isDynamic() && !second->physicsObject->isDynamic()) {
                continue;
            }
            // doesn't matter which collider checks collision
            const CollisionResult hit = first->checkCollision(second);
            if (!hit.colliding) {
                continue;
            }
            collidingPairs.emplace_back(first, second);
            contactsPerPair.emplace_back();

            // walls have 0 bounciness and friction, so use whichever collider has more
            // still an estimate since we ignore one objects parameters, but it's good enough for our
            // purposes
            const float bounciness = std::max(first->bounciness, second->bounciness);
            const float friction = std::max(first->friction, second->friction);
            for (const Vector2d &point : hit.contacts) {
                Contact contact{first->physicsObject, second->physicsObject, point.subtract(first->pos), point.subtract(second->pos),
                                hit.normal, 0, friction, 0, 0};


                const float approachSpeed = -relativeSpeed(contact.first, contact.second, contact.firstOffset, contact.secondOffset, hit.normal);

                // check for rest
                contact.targetSpeed = approachSpeed >= restThreshold ? approachSpeed * bounciness : 0;
                contactsPerPair.back().push_back(contact);
            }
        }
    }


    // a few passes over all the pairs so pushes can travel through stacks
    constexpr int passes = 4;
    for (int pass = 0; pass < passes; ++pass) {
        for (std::vector<Contact> &pairContacts : contactsPerPair) {
            // for each pair iterate a few times
            constexpr int solverIterations = 6; // seems to be optimal for now, this is to ensure that multipoint collisions don't disagree.
            //solve for each iteration (linear and angular velocity changes, contact points don't)
            for (int iteration = 0; iteration < solverIterations; ++iteration) {
                for (Contact &contact : pairContacts) {
                    applyClampedImpulse(contact.first, contact.second, contact.firstOffset, contact.secondOffset,
                                        contact.normal, contact.targetSpeed, contact.normalTotal, 0, std::numeric_limits<float>::max());
                    const float maxFriction = contact.friction * contact.normalTotal;
                    applyClampedImpulse(contact.first, contact.second, contact.firstOffset, contact.secondOffset,
                                        contact.normal.perpendicular(), 0, contact.frictionTotal, -maxFriction, maxFriction);
                }
            }
        }
    }

    // move overlapping pairs apart so objects don't clip into each other
    for (int pass = 0; pass < passes; ++pass) {
        for (auto &pair : collidingPairs) {
            pair.first->separateFrom(pair.second);
        }
    }

    // sync at the end because wikipedia said so
    for (auto &collider : collidersListGlobal) {
        collider->syncFromPhysics();
    }
}

void RectangleCollider::separateFrom(RectangleCollider *other) {
    syncFromPhysics();
    other->syncFromPhysics();
    const CollisionResult hit = checkCollision(other);
    if (!hit.colliding || hit.depth <= 0) {
        return;
    }

    // split the push by mass, so a wall doesn't move and two equal boxes move half each
    const float thisInverseMass = physicsObject->getInverseMass();
    const float otherInverseMass = other->physicsObject->getInverseMass();
    const float totalInverseMass = thisInverseMass + otherInverseMass;
    physicsObject->translate(hit.normal.scale(hit.depth * thisInverseMass / totalInverseMass));
    other->physicsObject->translate(hit.normal.scale(-hit.depth * otherInverseMass / totalInverseMass));
}

CollisionResult RectangleCollider::checkCollision(const RectangleCollider *other) const {
    CollisionResult result;

    // too far away to collide
    if (pos.subtract(other->pos).getMagnitude() > size.getMagnitude() + other->size.getMagnitude()) {
        return result;
    }

    // SAT: find the axis with the smallest overlap, no gap bigger than contactTolerance on any axis means they're touching
    const std::array<Vector2d, 4> cornersThis = getPoints();
    const std::array<Vector2d, 4> cornersOther = other->getPoints();
    const std::array<Vector2d, 4> axes = {{
        Vector2d(1, 0).rotate(rotation),
        Vector2d(0, 1).rotate(rotation),
        Vector2d(1, 0).rotate(other->rotation),
        Vector2d(0, 1).rotate(other->rotation)
    }};

    result.depth = std::numeric_limits<float>::max();
    int bestAxisIndex = 0;
    for (int axisIndex = 0; axisIndex < 4; ++axisIndex) {
        const Vector2d axis = axes[axisIndex];
        float minThis, maxThis, minOther, maxOther;
        project(cornersThis, axis, minThis, maxThis);
        project(cornersOther, axis, minOther, maxOther);

        const float pushPositive = maxOther - minThis;
        const float pushNegative = maxThis - minOther;
        if (pushPositive <= -contactTolerance || pushNegative <= -contactTolerance) {
            return CollisionResult();
        }
        if (pushPositive < result.depth) {
            result.depth = pushPositive;
            result.normal = axis;
            bestAxisIndex = axisIndex;
        }
        if (pushNegative < result.depth) {
            result.depth = pushNegative;
            result.normal = axis.inverse();
            bestAxisIndex = axisIndex;
        }
    }
    result.colliding = true;

    // contacts: clip the edge that hit to the face it hit, keep the points touching that face
    const bool referenceIsThis = bestAxisIndex < 2;
    const RectangleCollider *reference = referenceIsThis ? this : other;
    const RectangleCollider *incident = referenceIsThis ? other : this;
    const Vector2d referenceOutward = referenceIsThis ? result.normal.inverse() : result.normal;

    const std::array<Vector2d, 2> referenceEdge = reference->getEdgeFacing(referenceOutward);
    std::array<Vector2d, 2> incidentEdge = incident->getEdgeFacing(referenceOutward.inverse());
    const Vector2d edgeVector = referenceEdge[1].subtract(referenceEdge[0]);
    const Vector2d edgeDirection = edgeVector.scale(1.0f / edgeVector.getMagnitude());

    if (clipSegment(incidentEdge[0], incidentEdge[1], edgeDirection, referenceEdge[0].dot(edgeDirection), referenceEdge[1].dot(edgeDirection))) {
        for (const Vector2d &point : incidentEdge) {
            if (point.subtract(referenceEdge[0]).dot(referenceOutward) <= contactTolerance) {
                result.contacts.push_back(point);
            }
        }
    }
    if (result.contacts.empty()) {
        result.contacts.push_back(pos.add(other->pos).scale(0.5f));
    }
    return result;
}

std::array<Vector2d, 2> RectangleCollider::getEdgeFacing(const Vector2d direction) const {
    const std::array<Vector2d, 4> corners = getPoints();
    const Vector2d localDirection = direction.rotate(-rotation);
    int edgeIndex;
    if (std::fabs(localDirection.x) > std::fabs(localDirection.y)) {
        edgeIndex = localDirection.x > 0 ? 3 : 1;
    } else {
        edgeIndex = localDirection.y > 0 ? 0 : 2;
    }
    return {{corners[edgeIndex], corners[(edgeIndex + 1) % 4]}};
}

std::array<Vector2d, 4> RectangleCollider::getPoints() const {
    return {{
        pos.add(Vector2d( size.x,  size.y).rotate(rotation)),
        pos.add(Vector2d(-size.x,  size.y).rotate(rotation)),
        pos.add(Vector2d(-size.x, -size.y).rotate(rotation)),
        pos.add(Vector2d( size.x, -size.y).rotate(rotation))
    }};
}

Vector2d RectangleCollider::getPos() const {
    return pos;
}

Vector2d RectangleCollider::getSize() const {
    return size;
}

float RectangleCollider::getRotation() const {
    return rotation;
}
