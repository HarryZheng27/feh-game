//
// Created by harry on 11/27/2026.
//

#ifndef SDP_SIMULATOR_LINESEGMENT_H
#define SDP_SIMULATOR_LINESEGMENT_H
#include "Vector2d.h"


class LineSegment {
private:

public:
    LineSegment(Vector2d startpoint, Vector2d endpoint);
    void SetStart(Vector2d startpoint);
    void SetEnd(Vector2d endpoint);
    Vector2d start;
    Vector2d end;
};


#endif //SDP_SIMULATOR_LINESEGMENT_H
