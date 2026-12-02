#pragma once
#include <array>
#include <vector>

#include "PhysicsObject.h"
#include "Vector2d.h"

/**
 * result of a collision check between two colliders
 */
struct CollisionResult {
  /**
   * whether there was a collision
   */
  bool colliding = false;

  /**
   * normal vector of the collision
   */
  Vector2d normal;

  /**
   * collision depth
   */
  float depth = 0;

  /**
   * collision point
   */
  Vector2d contact;
};

class RectangleCollider {
private:
  Vector2d size;
  Vector2d pos;
  float rotation{};
  PhysicsObject *physicsObject;
  float bounciness, friction;

  /**
   * checks for a collision with another collider, uses SAT
   * @param other the collider to check against
   * @return the collision result
   */
  CollisionResult checkCollision(const RectangleCollider *other) const;

  /**
   * given a collision result, figure out what to do with the physics object
   * @param hit the collision to resolve
   */
  void resolveCollision(const CollisionResult &hit);

  /**
   * copies position and rotation from the physics object bound to this
   */
  void syncFromPhysics();

  /**
   * gets the corners of this, in order going around the rectangle
   * @return the 4 corners
   */
  std::array<Vector2d, 4> getPoints() const;

  /**
   * checks if a point is inside this
   * @param point the point to check
   * @return true if the point is inside or on the edge of this
   */
  bool containsPoint(Vector2d point) const;

  /**
   * projects corners onto an axis and finds the range they cover
   * @param corners the corners to project
   * @param axis unit vector to project onto
   * @param min set to the smallest projection
   * @param max set to the largest projection
   */
  static void project(const std::array<Vector2d, 4> &corners, Vector2d axis, float &min, float &max);

public:
  /**
   * Constructor
   * @param size Vector2d containing the size of the rectangle, when added to the center gives the top right corner
   * @param pos Vector2d containing the position of the center of the collider
   * @param physics_object physics object to bind to, use NULL if none
   * @param bounciness how much the object "bounces"
   * @param friction inverse of how much the object slides
   * @param rotation initial rotation in radians
   */
  RectangleCollider(Vector2d size, Vector2d pos, PhysicsObject *physics_object, float bounciness, float friction, float rotation);

  RectangleCollider(Vector2d size, Vector2d pos, float bounciness, float friction, float rotation);


  /**
   * tick the collider
   */
  void tick();

  Vector2d getPos() const;

  Vector2d getSize() const;
};
