//
// Created by harry on 11/27/2026.
//

#include "LineSegment.h"

#include "FEHLCD.h"

LineSegment::LineSegment(const Vector2d startpoint, const Vector2d endpoint) : start(startpoint), end(endpoint) {

}

void LineSegment::SetEnd(const Vector2d endpoint) {
    end = endpoint;
}

void LineSegment::SetStart(const Vector2d startpoint) {
    start = startpoint;
}


