#include "Vector2d.h"

#include <cmath>
#include <complex>
#include <vector>

Vector2d::Vector2d(const float x, const float y) : x(x), y(y) {}

float Vector2d::dot(const Vector2d other) const { return x * other.x + y * other.y; }

Vector2d Vector2d::add(const Vector2d other) const {
  return {x + other.x, y + other.y};
}

Vector2d Vector2d::subtract(const Vector2d other) const {
  return {x - other.x, y - other.y};
}

Vector2d::Vector2d() : x(0), y(0) {}

Vector2d Vector2d::rotate(const float radians) const {
  return {x*std::cos(radians) - y*std::sin(radians), x*std::sin(radians) + y*std::cos(radians)};
}

Vector2d Vector2d::inverse() const {
  return {-x, -y};
}

Vector2d Vector2d::scale(const float factor) const {
  return {x * factor, y * factor};
}

float Vector2d::getMagnitude() const {
  return std::sqrt(x*x + y*y);
}

float Vector2d::cross(const Vector2d other) const {
  return x * other.y - y * other.x;
}

Vector2d Vector2d::perpendicular() const {
  return {-y, x};
}

Vector2d Vector2d::getAverage(const std::vector<Vector2d > &points) {
  float avgx = 0;
  float avgy = 0;
  for (int i = 0; i < points.size(); ++i) {
    avgx += (points[i].x-avgx)/(i+1);
    avgy += (points[i].y-avgy)/(i+1);
  }
  return {avgx, avgy};
}
