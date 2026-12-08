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

/**
 * @author Harry Zheng
 */
class BoxRenderer {
public:
    /**
     * draws the collider as a plain purple box
     * @param collider the collider to draw, the renderer follows it
     */
    BoxRenderer(const RectangleCollider &collider);

    /**
     * draws the collider as a box filled with a color
     * @param collider the collider to draw, the renderer follows it
     * @param color fill color
     */
    BoxRenderer(const RectangleCollider &collider, unsigned int color);

    /**
     * draws a sprite where the collider is, the sprite isn't rotated
     * @param collider the collider to follow
     * @param sprite the sprite, drawn from the collider's top left corner
     */
    BoxRenderer(const RectangleCollider &collider, FEHImage sprite);

    /**
     * plays an animation where the collider is, the frames aren't rotated
     * @param collider the collider to follow
     * @param sprites animation frames, in order, drawn from the collider's top left corner
     */
    BoxRenderer(const RectangleCollider &collider, std::vector<FEHImage> sprites);

    /**
     * draws the collider as a box filled with a color, with sprites stuck to it that spin with it
     * @param collider the collider to draw, the renderer follows it
     * @param color fill color
     * @param features sprites drawn on top of the box
     */
    BoxRenderer(const RectangleCollider &collider, unsigned int color, const std::vector<RenderedFeature> &features);

    /**
     * draws this, call once per tick, also moves the animation along if this is animated
     */
    void tick();

    /**
     * draws every feature at its offset, spun around the box's center by the box's rotation
     */
    void renderFeatures() const;

    /**
     * @param framesPerAnimation how many ticks each animation frame is held for, higher is slower
     */
    void setFramesPerAnimation(int framesPerAnimation);

    /**
     * jumps the animation to a frame
     * @param index index into the animation frames
     */
    void setFrame(int index);

    /**
     * @param on whether the animation moves forward, false holds the current frame
     */
    void setAnimating(bool on);

    /**
     * @param color new fill color
     */
    void setColor(unsigned int color);

    /**
     * replaces the sprites drawn on top of the box
     * @param features new features
     */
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
