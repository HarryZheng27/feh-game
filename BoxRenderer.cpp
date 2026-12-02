//
// Created by harry on 11/24/2026.
//

#include "BoxRenderer.h"

#include <algorithm>

BoxRenderer::BoxRenderer(const RectangleCollider &collider) : collider(&collider) {
    renderType = RendererType::DEFAULT;
}

BoxRenderer::BoxRenderer(const RectangleCollider &collider, const FEHImage sprite) : collider(&collider), sprite(sprite) {
    renderType = RendererType::COLLIDER_WITH_SPRITE;
}

BoxRenderer::BoxRenderer(const RectangleCollider &collider, const unsigned int color) : collider(&collider), color(color) {
    renderType = RendererType::COLLIDER_COLORED;
}

BoxRenderer::BoxRenderer(const RectangleCollider &collider, const std::vector<FEHImage> &sprites) : collider(&collider), sprites((sprites)){
    renderType = RendererType::COLLIDER_WITH_ANIMATION;
}

void BoxRenderer::fillClipped(int left, int top, int width, int height) {
    // make sure we don't try to render off the screen
    int right = left + width;
    int bottom = top + height;
    left = std::max(left, 0);
    top = std::max(top, 0);
    right = std::min(right, LCD_WIDTH);
    bottom = std::min(bottom, LCD_HEIGHT);
    if (right > left && bottom > top) {
        LCD.FillRectangle(left, top, right - left, bottom - top);
    }
}

void BoxRenderer::tick() {
    // collider pos is the center and size is half-extents, LCD wants top-left corner and full width/height
    const Vector2d pos = collider->getPos();
    const Vector2d size = collider->getSize();
    const int left = static_cast<int>(pos.x - size.x);
    const int top = static_cast<int>(pos.y - size.y);
    const int width = static_cast<int>(size.x * 2);
    const int height = static_cast<int>(size.y * 2);

    switch (renderType) {
        case RendererType::DEFAULT:
            LCD.SetFontColor(PURPLE);
            fillClipped(left, top, width, height);
            break;
        case RendererType::COLLIDER_COLORED:
            LCD.SetFontColor(color);
            fillClipped(left, top, width, height);
            break;
        case RendererType::COLLIDER_WITH_SPRITE:
            sprite.Draw(left, top);
            break;
        case RendererType::COLLIDER_WITH_ANIMATION:
            sprites[animationCount].Draw(left, top);
            if (++animationCount && ++delayCount >= frameDelay) {
                delayCount = 0;
                if (++animationCount >= sprites.size()) {
                    animationCount = 0;
                }
            }
            break;
    }
}

void BoxRenderer::setFrame(int index) {
    animationCount = index;
    delayCount = 0;
}

void BoxRenderer::setAnimating(bool on) {
    animating = on;
}