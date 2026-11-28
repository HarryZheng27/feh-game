#include "PhysicsObject.h"
PhysicsObject::PhysicsObject(const float x, const float y, const float mass, const bool dynamic)
    : dynamic(dynamic), mass(mass), posX(x), posY(y) {
    velX = 0;
    velY = 0;
    rotation = 0;
    angularVelocity = 0;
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
        velY -= GRAVITY_CONSTANT;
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
