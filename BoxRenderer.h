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

/**
 * a sprite stuck to a box, it follows the box's rotation around its center
 * (the sprite itself isn't rotated, only where it's drawn)
 */
struct RenderedFeature {
    FEHImage sprite;
    /**
     * where the sprite's center sits, relative to the box's center before rotation
     */
    Vector2d offset;
    /**
     * the sprite's width and height in pixels, used to center it on offset
     */
    Vector2d spriteSize;
};

class BoxRenderer {
public:
    BoxRenderer(const RectangleCollider &collider);
    BoxRenderer(const RectangleCollider &collider, unsigned int color);
    BoxRenderer(const RectangleCollider &collider, FEHImage sprite);
    BoxRenderer(const RectangleCollider &collider, std::vector<FEHImage> sprites);
    BoxRenderer(const RectangleCollider &collider, unsigned int color, const std::vector<RenderedFeature> &features);
    void tick();
    void renderFeatures() const;
    void setFramesPerAnimation(int framesPerAnimation);
    void setFrame(int index);
    void setAnimating(bool on);
    void setColor(unsigned int color);
    void setFeatures(const std::vector<RenderedFeature> &features);
private:
    /**
     * fills a rectangle, trimmed to the part that's on screen
     */
    void drawRectangle() const;
    std::vector<RenderedFeature> features;
    const RectangleCollider *collider; // pointer so the renderer follows the real (ticked) collider
    FEHImage sprite;
    std::vector<FEHImage> sprites;
    unsigned int color{};
    RendererType renderType;
    int animationCount = 0;
    bool animating = true;
    int framesPerAnimation = 1;
    int frameCount = 0;
};


#endif //SDP_SIMULATOR_BOXRENDERER_H
