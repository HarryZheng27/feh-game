//
// Created by harry on 11/27/2026.
//

#include "LineRenderer.h"

#include "FEHLCD.h"

LineRenderer::LineRenderer(const bool arrow, const LineSegment &line, unsigned int color) : arrow(arrow), line(line), color(color) {
}

void LineRenderer::render() {
    LCD.SetFontColor(color);
    LCD.DrawLine(line.start.x, line.start.y, line.end.x, line.end.y);
}
