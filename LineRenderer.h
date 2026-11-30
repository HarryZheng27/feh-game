//
// Created by harry on 11/27/2026.
//

#ifndef SDP_SIMULATOR_LINERENDERER_H
#define SDP_SIMULATOR_LINERENDERER_H
#include "LineSegment.h"


class LineRenderer {
public:
    LineRenderer(bool arrow, const LineSegment &line, unsigned int color);
    void render() const;

private:
    bool arrow;
    LineSegment line;
    unsigned int color;
};


#endif //SDP_SIMULATOR_LINERENDERER_H
