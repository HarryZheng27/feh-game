#include "RectangleCollider.h"

#include <complex>
#include <limits>
#include <math.h>

#include <utility>

#include "Vector2d.h"
constexpr double PI = 3.14159265358979323846;

std::vector<RectangleCollider *> RectangleCollider::colliders;

RectangleCollider::RectangleCollider(Vector2d size, Vector2d pos, PhysicsObject *physics_object, float bounciness, float friction, float rotation) : size(size),
                                                                                                                                                     pos(pos), rotation(rotation) {
    this->physicsObject = physics_object;
    this->bounciness = bounciness;
    this->friction = friction;
    colliders.push_back(this);
}

void RectangleCollider::tick() {
    for (RectangleCollider* collider : colliders) {
        if (collider != this) {
            std::pair<bool, Vector2d> collideResult = checkCollision(collider);
            if (collideResult.first) {
                physicsObject->applyForceFromLocation()
            }


        }
    }
}

std::pair<bool, Vector2d> RectangleCollider::checkCollision(RectangleCollider *other) {
    if (pos.subtract(other->pos).getMagnitude() < size.getMagnitude() + other->size.getMagnitude()) {
        std::vector<Vector2d> points;
        if ((abs(rotation/(2*PI)) < 0.1 || abs(rotation/(2*PI) - PI) < 0.1) && (abs(other->rotation/(2*PI)) < 0.1 || abs(other->rotation/(2*PI) - PI) < 0.1)) {
            std::array<Vector2d, 4> pointsthis = getPoints();
            std::array<Vector2d, 4> pointsOther = other->getPoints();
            for (Vector2d &point : pointsthis) {
                const Vector2d otherTopRightCorner = other->getPos().add(other->getSize());
                const Vector2d otherBottomLeftCorner = other->getPos().add(other->getSize().inverse());
                if ((point.x < otherTopRightCorner.x && point.x > otherBottomLeftCorner.x) && (point.y > otherBottomLeftCorner.y && point.y < otherTopRightCorner.y)) {
                    points.push_back(point);
                }
            }
            for (Vector2d &point : pointsOther) {
                const Vector2d otherTopRightCorner = getPos().add(getSize());
                const Vector2d otherBottomLeftCorner = getPos().add(getSize().inverse());
                if ((point.x < otherTopRightCorner.x && point.x > otherBottomLeftCorner.x) && (point.y > otherBottomLeftCorner.y && point.y < otherTopRightCorner.y)) {
                    points.push_back(point);
                }
            }
        }
        else if (abs(rotation/(2*PI)) < 0.1 || abs(rotation/(2*PI) - PI) < 0.1) {
            const std::array<Line, 4> linesOther = other->getLines();
            for (int i = 0; i < 4; i++) {
                std::array<Vector2d, 4> intersections;
                const Vector2d otherTopRightCorner = getPos().add(getSize());
                const Vector2d otherBottomLeftCorner = getPos().add(getSize().inverse());
                intersections[0] = {
                    otherTopRightCorner.x,
                    linesOther[i].slope * (otherTopRightCorner.x - linesOther[i].point.x) + linesOther[i].point.y
                };
                intersections[1] = {
                    linesOther[i].point.x + (otherTopRightCorner.y - linesOther[i].point.y) / linesOther[i].slope,
                    otherTopRightCorner.y
                };
                intersections[2] = {
                    otherBottomLeftCorner.x,
                    linesOther[i].slope * (otherBottomLeftCorner.x - linesOther[i].point.x) + linesOther[i].point.y
                };
                intersections[3] = {
                    linesOther[i].point.x + (otherBottomLeftCorner.y - linesOther[i].point.y) / linesOther[i].slope,
                    otherBottomLeftCorner.y
                };

                for (Vector2d &point : intersections) {
                    if (point.x < linesOther[i].right && point.x > linesOther[i].left && point.x < otherTopRightCorner.x && point.x > otherBottomLeftCorner.x) {
                        points.push_back(point);
                    }
                }

            }
        }
        else if (abs(other->rotation/(2*PI)) < 0.1 || abs(other->rotation/(2*PI) - PI) < 0.1) {
            const std::array<Line, 4> linesOther = getLines();
            for (int i = 0; i < 4; i++) {
                std::array<Vector2d, 4> intersections;
                const Vector2d otherTopRightCorner = other->getPos().add(getSize());
                const Vector2d otherBottomLeftCorner = other->getPos().add(getSize().inverse());
                intersections[0] = {
                    otherTopRightCorner.x,
                    linesOther[i].slope * (otherTopRightCorner.x - linesOther[i].point.x) + linesOther[i].point.y
                };
                intersections[1] = {
                    linesOther[i].point.x + (otherTopRightCorner.y - linesOther[i].point.y) / linesOther[i].slope,
                    otherTopRightCorner.y
                };
                intersections[2] = {
                    otherBottomLeftCorner.x,
                    linesOther[i].slope * (otherBottomLeftCorner.x - linesOther[i].point.x) + linesOther[i].point.y
                };
                intersections[3] = {
                    linesOther[i].point.x + (otherBottomLeftCorner.y - linesOther[i].point.y) / linesOther[i].slope,
                    otherBottomLeftCorner.y
                };

                for (Vector2d &point : intersections) {
                    if (point.x < linesOther[i].right && point.x > linesOther[i].left && point.x < otherTopRightCorner.x && point.x > otherBottomLeftCorner.x) {
                        points.push_back(point);
                    }
                }
            }
        }
        else{
            const std::array<Line, 4> lines = getLines();
            const std::array<Line, 4> linesOther = other->getLines();

            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    Vector2d point = findIntercept(lines[j], linesOther[i]);
                    if (point.x < lines[j].right && point.x > lines[j].left && point.x < linesOther[j].right && point.x > linesOther[j].left) {
                        points.push_back(point);
                    }
                }
            }

        }
        return {true, Vector2d::getAverage(points)};
    }
    return {false, {}};
}

Vector2d RectangleCollider::findIntercept(const Line &a, const Line &b) {
    float x = (a.slope*a.point.x - b.slope*b.point.x + b.point.y - a.point.y)/(a.slope - b.slope);
    return {x, a.slope * (x - a.point.x) + a.point.y};
}

std::array<Line, 4> RectangleCollider::getLines() const {
    const std::array<Vector2d, 4> points = getPoints();
    std::array<Line, 4> lines{};
    for (int i = 0, j = 3; i < 4; j = i++) {
        if (fabs(points[j].x - points[i].x) == 0) {
            lines[i].slope = NULL;
        }else {
            lines[i].slope = fabs(points[j].y - points[i].y)/fabs(points[j].x - points[i].x);
            lines[i].point = points[j];
        }
        lines[i].left = std::min(points[j].x, points[i].x);
        lines[i].right = std::max(points[j].x, points[i].x);
    }
    return lines;
}

std::array<Vector2d, 4> RectangleCollider::getPoints() const {
    std::array<Vector2d, 4> points;
    Vector2d rotated = size.rotate(rotation);
    points[0] = pos.add(rotated);
    rotated = rotated.inverse();
    points[1] = pos.add(rotated);
    rotated = Vector2d(-rotated.x, rotated.y);
    points[2] = pos.add(rotated);
    rotated = rotated.inverse();
    points[3] = pos.add(rotated);
    return points;
}

Vector2d RectangleCollider::getPos() const {
    return pos;
}

Vector2d RectangleCollider::getSize() const {
    return size;
}

