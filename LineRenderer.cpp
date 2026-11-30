//
// Created by harry on 11/27/2026.
//

#include "LineRenderer.h"
#include "PhysicsObject.h"
#include "FEHLCD.h"
constexpr float headLength = 6;
constexpr float headAngle  = PI / 3;

LineRenderer::LineRenderer(const bool arrow, const LineSegment &line, unsigned int color) : arrow(arrow), line(line), color(color) {
}

void LineRenderer::render() const {
    LCD.SetFontColor(color);
    LCD.DrawLine(line.start.x, line.start.y, line.end.x, line.end.y);
    if (arrow) {
        const Vector2d dir = line.end.subtract(line.start);
        const float length = dir.getMagnitude();

        const Vector2d back(-dir.x / length * headLength, -dir.y / length * headLength);

        const Vector2d left  = line.end.add(back.rotate( headAngle));
        const Vector2d right = line.end.add(back.rotate(-headAngle));

        LCD.DrawLine(line.end.x, line.end.y, left.x,  left.y);
        LCD.DrawLine(line.end.x, line.end.y, right.x, right.y);
    }
}
