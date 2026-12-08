#pragma once

#define GRAVITY_CONSTANT 0.4 // pixels/frame^2, POSITIVE! (screen y grows downward)

#include "Vector2d.h"
constexpr double PI = 3.14159265358979323846;

/**
 * references:
 * https://github.com/erincatto/box2d-lite
 */

/**
 * represents an object with physics, has gravity and forces can be applied to it
 * @author Harry Zheng
 */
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
  float inertia;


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

  /**
   * applies a force from a location, unused
   * @param force force vector
   * @param loc location vector
   */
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
   * @return mass of this
   */
  float getMass() const;
  /**
  * @return inertia of this
  */
  float getInertia() const;

  /**
   * sets the inertia of this to the new inertia passed in
   * @param newInertia new intertia
   */
  void setInertia(float newInertia);

  /**
   * @return angular velocity of this
   */
  float getAngularVelocity() const;

  /**
   * sets the angular velocity of this
   * @param newAngularVelocity new angular velocity to set
   */
  void setAngularVelocity(float newAngularVelocity);

  /**
   * sets the rotation of this to new rotation
   * @param newRotation rotation in radians
   */
  void setRotation(float newRotation);

  /**
   * @return 1 / mass, or 0 if this isn't dynamic (infinite mass)
   */
  float getInverseMass() const;

  /**
   * @return 1 / inertia, or 0 if this isn't dynamic (infinite inertia)
   */
  float getInverseInertia() const;

  /**
   * instantly changes velocity and spin as if hit at a point, does nothing if this isn't dynamic
   * @param impulse the impulse to apply
   * @param contactOffset where it's applied, relative to the center of this
   */
  void applyImpulse(Vector2d impulse, Vector2d contactOffset);

  /**
   * @param offset point relative to the center of this
   * @return velocity of that point, including spin
   */
  Vector2d getPointVelocity(Vector2d offset) const;

  /**
   * tick this
   */
  void tick();

};
