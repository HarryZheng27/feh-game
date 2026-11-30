#include "PhysicsObject.h"

std::vector<PhysicsObject *> PhysicsObject::physics_objects;

PhysicsObject::PhysicsObject(const float x, const float y, const float mass, const bool dynamic)
    : dynamic(dynamic), mass(mass), posX(x), posY(y) {
    velX = 0;
    velY = 0;
    rotation = 0;
    angularVelocity = 0;
    physics_objects.push_back(this);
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
    if (dynamic) {
        posY += velY;
        posX += velX;
        velY += GRAVITY_CONSTANT; // +y is down on the LCD
        rotation += angularVelocity;
    }

}

void PhysicsObject::applyForceFromLocation(Vector2d force, Vector2d loc) {
    if (!dynamic) {
        return;
    }

    velX += force.x / mass;
    velY += force.y / mass;

    const Vector2d r(loc.x - posX, loc.y - posY);
    const float torque = r.x * force.y - r.y * force.x;

    angularVelocity += torque / mass;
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
