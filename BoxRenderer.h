//
// Created by harry on 11/24/2026.
//

#ifndef SDP_SIMULATOR_BOXRENDERER_H
#define SDP_SIMULATOR_BOXRENDERER_H
#include "FEHLCD.h"
#include "FEHImages.h"
#include "RectangleCollider.h"

enum class RendererType {
    DEFAULT,
    COLLIDER_COLORED,
    COLLIDER_WITH_SPRITE,
    COLLIDER_WITH_ANIMATION

};
class BoxRenderer {
public:
    BoxRenderer(const RectangleCollider &collider);
    BoxRenderer(const RectangleCollider &collider, unsigned int color);
    BoxRenderer(const RectangleCollider &collider, FEHImage sprite);
    BoxRenderer(const RectangleCollider &collider, const std::vector<FEHImage> &sprites);
    void tick();
    void setFrame(int index);
    void setAnimating(bool on);
private:
    /**
     * fills a rectangle, trimmed to the part that's on screen
     */
    static void fillClipped(int left, int top, int width, int height);

    const RectangleCollider *collider; // pointer so the renderer follows the real (ticked) collider
    FEHImage sprite;
    std::vector<FEHImage> sprites;
    unsigned int color{};
    RendererType renderType;
    int animationCount = 0;
    bool animating = true;
    int frameDelay = 10;
    int delayCount = 0;
};


#endif //SDP_SIMULATOR_BOXRENDERER_H
