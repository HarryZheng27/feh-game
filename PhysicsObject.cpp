#include "PhysicsObject.h"

#include <cmath>


PhysicsObject::PhysicsObject(const float x, const float y, const float mass, const bool dynamic)
    : dynamic(dynamic), mass(mass), posX(x), posY(y) {
    velX = 0;
    velY = 0;
    rotation = 0;
    angularVelocity = 0;
    inertia = mass;
}

void PhysicsObject::applyForceFromOther(float force, PhysicsObject other) {
    if (!dynamic) {
        return;
    }

    const Vector2d direction(posX - other.posX, posY - other.posY);
    const float distance = direction.getMagnitude();
    if (distance == 0) {
        return;
    }

    const float accel = force / mass;
    velX += direction.x / distance * accel;
    velY += direction.y / distance * accel;
}

void PhysicsObject::tick() {
    if (!dynamic) {
        return;
    }
    velY += GRAVITY_CONSTANT; // +y is down on the LCD
    posY += velY;
    posX += velX;
    if (std::fabs(angularVelocity) < 0.002f) {
        angularVelocity = 0;
    }
    rotation += angularVelocity;
    angularVelocity *= 0.99f;
}

void PhysicsObject::applyForceFromLocation(const Vector2d force, const Vector2d loc) {
    applyImpulse(force, loc.subtract(getPos()));
}

Vector2d PhysicsObject::getPos() const {
    return {posX, posY};
}

float PhysicsObject::getRotation() const {
    return rotation;
}

Vector2d PhysicsObject::getVelocity() const {
    return {velX, velY};
}

void PhysicsObject::setVelocity(const Vector2d velocity) {
    if (!dynamic) {
        return;
    }
    velX = velocity.x;
    velY = velocity.y;
}

void PhysicsObject::translate(const Vector2d offset) {
    if (!dynamic) {
        return;
    }
    posX += offset.x;
    posY += offset.y;
}

bool PhysicsObject::isDynamic() const {
    return dynamic;
}

float PhysicsObject::getMass() const {
    return mass;
}

float PhysicsObject::getInertia() const {
    return inertia;
}

void PhysicsObject::setInertia(const float newInertia) {
    inertia = newInertia;
}

float PhysicsObject::getAngularVelocity() const {
    return angularVelocity;
}

void PhysicsObject::setAngularVelocity(const float newAngularVelocity) {
    if (dynamic) {
        angularVelocity = newAngularVelocity;
    }
}

void PhysicsObject::setRotation(const float newRotation) {
    rotation = newRotation;
}

float PhysicsObject::getInverseMass() const {
    return dynamic ? 1.0f / mass : 0.0f;
}

float PhysicsObject::getInverseInertia() const {
    return dynamic ? 1.0f / inertia : 0.0f;
}

void PhysicsObject::applyImpulse(const Vector2d impulse, const Vector2d contactOffset) {
    if (!dynamic) {
        return;
    }
    velX += impulse.x / mass;
    velY += impulse.y / mass;
    angularVelocity += contactOffset.cross(impulse) / inertia;
}

Vector2d PhysicsObject::getPointVelocity(const Vector2d offset) const {
    return getVelocity().add(offset.perpendicular().scale(angularVelocity));
}
