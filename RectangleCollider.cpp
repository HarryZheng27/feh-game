#include "RectangleCollider.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "BoxRenderer.h"
#include "globals.h"
#include "Vector2d.h"


RectangleCollider::RectangleCollider(Vector2d size, Vector2d pos, PhysicsObject *physics_object, float bounciness, float friction, float rotation) : size(size),
                                                                                                                                                     pos(pos), rotation(rotation) {
    this->physicsObject = physics_object;
    this->bounciness = bounciness;
    this->friction = friction;
}

RectangleCollider::RectangleCollider(Vector2d size, Vector2d pos, float bounciness, float friction, float rotation) : size(size), pos(pos), rotation(rotation) {
    this->physicsObject = nullptr;
    this->bounciness = bounciness;
    this->friction = friction;
}

void RectangleCollider::syncFromPhysics() {
    if (physicsObject != nullptr) {
        pos = physicsObject->getPos();
        rotation = physicsObject->getRotation();
    }
}

void RectangleCollider::tick() {
    // no need to parse collisions if the physics object isn't dynamic
    if (physicsObject == nullptr) {
        return;
    }
    if (!physicsObject->isDynamic()) {
        return;
    }

    syncFromPhysics();
    for (auto &collider: collidersListGlobal) {
        if (collider.get() != this) {
            collider->syncFromPhysics();
            const CollisionResult hit = checkCollision(collider.get());
            if (hit.colliding) {
                resolveCollision(hit);
            }
        }
    }
}

void RectangleCollider::resolveCollision(const CollisionResult &hit) {
    // push straight out of the other collider so we're no longer overlapping
    physicsObject->translate(hit.normal.scale(hit.depth));
    syncFromPhysics();

    // split velocity into the part going into the surface and the part sliding along it
    const Vector2d velocity = physicsObject->getVelocity();
    const float normalSpeed = velocity.dot(hit.normal);
    if (normalSpeed >= 0) {
        return; // already moving away from the surface
    }
    const Vector2d normalVelocity = hit.normal.scale(normalSpeed);
    const Vector2d tangentVelocity = velocity.subtract(normalVelocity);


    const float restThreshold = GRAVITY_CONSTANT * 2;
    const float bounce = -normalSpeed < restThreshold ? 0 : bounciness;

    physicsObject->setVelocity(tangentVelocity.scale(1 - friction).subtract(normalVelocity.scale(bounce)));
}

CollisionResult RectangleCollider::checkCollision(const RectangleCollider *other) const {
    CollisionResult result;

    // too far away to collide
    if (pos.subtract(other->pos).getMagnitude() > size.getMagnitude() + other->size.getMagnitude()) {
        return result;
    }

    //otherwise use SAT to determine collision parameters
    const std::array<Vector2d, 4> cornersThis = getPoints();
    const std::array<Vector2d, 4> cornersOther = other->getPoints();


    const std::array<Vector2d, 4> axes = {{
        Vector2d(1, 0).rotate(rotation),
        Vector2d(0, 1).rotate(rotation),
        Vector2d(1, 0).rotate(other->rotation),
        Vector2d(0, 1).rotate(other->rotation)
    }};

    float minDepth = std::numeric_limits<float>::max();
    Vector2d bestNormal;

    for (const Vector2d &axis : axes) {
        float minThis, maxThis, minOther, maxOther;
        project(cornersThis, axis, minThis, maxThis);
        project(cornersOther, axis, minOther, maxOther);


        const float pushPositive = maxOther - minThis;
        const float pushNegative = maxThis - minOther;


        if (pushPositive <= 0 || pushNegative <= 0) {
            return result;
        }

        if (pushPositive < minDepth) {
            minDepth = pushPositive;
            bestNormal = axis;
        }
        if (pushNegative < minDepth) {
            minDepth = pushNegative;
            bestNormal = axis.inverse();
        }
    }

    result.colliding = true;
    result.normal = bestNormal;
    result.depth = minDepth;

    // contact point is average of every corner that's inside the other rectangle
    std::vector<Vector2d> contacts;
    for (const Vector2d &corner : cornersThis) {
        if (other->containsPoint(corner)) {
            contacts.push_back(corner);
        }
    }
    for (const Vector2d &corner : cornersOther) {
        if (containsPoint(corner)) {
            contacts.push_back(corner);
        }
    }
    if (contacts.empty()) {
        contacts.push_back(Vector2d::getAverage({pos, other->pos}));
    }
    result.contact = Vector2d::getAverage(contacts);

    return result;
}

/**
 * projects corners onto an axis and set min and max
 * @param corners corners of the object to project
 * @param axis axis to project to
 * @param min min gap
 * @param max max gap
 */
void RectangleCollider::project(const std::array<Vector2d, 4> &corners, const Vector2d axis, float &min, float &max) {
    min = max = corners[0].dot(axis);
    for (int i = 1; i < 4; i++) {
        const float d = corners[i].dot(axis);
        min = std::min(min, d);
        max = std::max(max, d);
    }
}

bool RectangleCollider::containsPoint(const Vector2d point) const {
    // projection of point to rotated axis based on collider rotation
    const Vector2d local = point.subtract(pos).rotate(-rotation);
    return std::fabs(local.x) <= size.x && std::fabs(local.y) <= size.y;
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
