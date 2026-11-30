#pragma once

#define GRAVITY_CONSTANT 0.2 // pixels/frame^2, POSITIVE! (screen y grows downward)
#include <vector>

#include "Vector2d.h"
constexpr double PI = 3.14159265358979323846;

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
   * @param other the other object
   */
  void applyForceFromOther(float force, PhysicsObject other);

  void applyForceFromLocation(Vector2d force, Vector2d loc);

  /**
   * @return position of this as vector
   */
  Vector2d getPos() const;

  /**
   * @return rotation of this, in radians, COUNTERCLOCKWISE!!!!!!
   */
  float getRotation() const;

  /**
   * @return velocity of this, in pixels per tick
   */
  Vector2d getVelocity() const;

  /**
   * sets the velocity of this, does nothing if this isn't dynamic
   * @param velocity new velocity, in pixels per tick
   */
  void setVelocity(Vector2d velocity);

  /**
   * pretty self explanatory, does nothing if this is not dynamic
   * @param offset vector to move by
   */
  void translate(Vector2d offset);

  /**
   * @return whether this is dynamic
   */
  bool isDynamic() const;

  /**
   * tick this
   */
  void tick();

  static std::vector<PhysicsObject*> physics_objects;
};
