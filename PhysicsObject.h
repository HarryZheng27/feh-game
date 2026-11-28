#pragma once

#define GRAVITY_CONSTANT 9.81;// some arbitrary value, POSITIVE!
#include "Vector2d.h"

class PhysicsObject {
private:
  bool dynamic;
  float mass;
  float posX;
  float posY;
  float velX;
  float velY;
  float rotation;
  float angularVelocity;


public:
  /**
   * constructor
   * @param x
   * @param y
   * @param mass mass of the object
   * @param dynamic whether the object should move or not
   */
  PhysicsObject(float x, float y, float mass, bool dynamic);

  /**
   * apply a force to this from another object
   * @param force force applied to this
   * @param other the other object, this is for determining the direction at which the force is coming from
   */
  void applyForceFromOther(float force, PhysicsObject other);

  void applyForceFromLocation(Vector2d force, Vector2d loc);

  /**
   * tick this
   */
  void tick();
};
