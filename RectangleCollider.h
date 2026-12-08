#pragma once
#include <array>
#include <memory>
#include <vector>

#include "PhysicsObject.h"
#include "Vector2d.h"

/**
 * References:
 * https://dyn4j.org/2010/01/sat/
 */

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
   * collision depth, negative if they're just barely not touching
   */
  float depth = 0;

  /**
   * collision points
   */
  std::vector<Vector2d> contacts;
};

/**
 * class that represents a rectangular object with collision
 * @author Harry Zheng
 */
class RectangleCollider {
private:
  Vector2d size;
  Vector2d pos;
  float rotation{}; //{} initializes to 0.0f
  PhysicsObject *physicsObject;
  std::unique_ptr<PhysicsObject> ownedPhysicsObject; // static body made for colliders that weren't given one
  float bounciness, friction;

  /**
   * checks for a collision with another collider, using SAT
   * @param other the collider to check against
   * @return the collision result
   */
  CollisionResult checkCollision(const RectangleCollider *other) const;

  /**
   * moves this and another collider apart if they overlap, split by mass, where the larger mass object moves less
   * @param other the collider to move away from
   */
  void separateFrom(RectangleCollider *other);

  /**
   * copies position and rotation from the physics object bound to this
   */
  void syncFromPhysics();

  /**
   * gets the edge of this whose outside faces the most toward a direction
   * @param direction the direction to face
   * @return the edge's 2 corners, in the same order as getPoints
   */
  std::array<Vector2d, 2> getEdgeFacing(Vector2d direction) const;

public:
  /**
   * @return rotation of this, in radians, counterclockwise
   */
  float getRotation() const;

  /**
   * gets the corners of this, in order going around the rectangle
   * @return the 4 corners
   */
  std::array<Vector2d, 4> getPoints() const;
  /**
   * Constructor
   * @param size Vector2d containing the size of the rectangle, when added to the center gives the top right corner
   * @param pos Vector2d containing the position of the center of the collider
   * @param physics_object physics object to bind to, nullptr makes a static one
   * @param bounciness how much the object "bounces"
   * @param friction inverse of how much the object slides
   * @param rotation initial rotation in radians
   */
  RectangleCollider(Vector2d size, Vector2d pos, PhysicsObject *physics_object, float bounciness, float friction, float rotation);

  /**
  * Constructor without physics, physicsobject is initialized to an static object with infinite mass
  * @param size Vector2d containing the size of the rectangle, when added to the center gives the top right corner
  * @param pos Vector2d containing the position of the center of the collider
  * @param bounciness how much the object "bounces"
  * @param friction inverse of how much the object slides
  * @param rotation initial rotation in radians
  */
  RectangleCollider(Vector2d size, Vector2d pos, float bounciness, float friction, float rotation);


  /**
   * finds every collision between colliders in arg and resolves them all together, call once per tick
   */
  static void solveAllCollisions(const std::vector<std::unique_ptr<RectangleCollider>> &colliders);

  /**
   *
   * @return the position of this, as a vector
   */
  Vector2d getPos() const;

  /**
   *
   * @return the half-size of this, as a vector
   */
  Vector2d getSize() const;
};
