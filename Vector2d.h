#pragma once
#include <vector>

/**
 * Helper class that represents a Vector in 2-dimensional space
 * @author Harry Zheng
 */
class Vector2d {
public:
  /**
   * constructor
   * @param x x value of this
   * @param y y value of this
   */
  Vector2d(float x, float y);

  /**
   * default constructor
   */
  Vector2d();

  /**
   * x value, right side positive
   */
  float x;

  /**
   * y value, down positive
   */
  float y;

  /**
   * @brief adds a vector to this
   * @param other the vector to be added to this
   * @return the resulting vector
   */
  Vector2d add(Vector2d other) const;

  /**
   * @brief dots this vector with another vector
   * @param other the vector to be dotted with
   * @return the resulting vector
   */
  float dot(Vector2d other) const;

  /**
   * @brief subtracts another vector from this
   * @param other the vector that should be subtracted
   * @return the resulting vector
   */
  Vector2d subtract(Vector2d other) const;

  /**
   * @brief rotates this by radians
   * @param radians radians to rotate by counter-clockwise
   * @return the resulting rotated vector
   */
  Vector2d rotate(float radians) const;

  /**
   * @brief inverts this
   * @return the inverted vector
   */
  Vector2d inverse() const;

  /**
   * @brief multiplies this by a scalar
   * @param factor the scalar to multiply by
   * @return the resulting vector
   */
  Vector2d scale(float factor) const;

  /**
   * gets the magnitude of this
   * @return the magnitude of this
   */
  float getMagnitude() const;

  /**
   * 2d cross product, the z of the 3d cross product
   * @param other the vector to cross with
   * @return x * other.y - y * other.x
   */
  float cross(Vector2d other) const;

  /**
   * @return this rotated 90 degrees, (-y, x)
   */
  Vector2d perpendicular() const;

  /**
   *
   * @param points list of points expressed as vectors
   * @return the average of the points passed in
   */
  static Vector2d getAverage(const std::vector<Vector2d> &points);
};
