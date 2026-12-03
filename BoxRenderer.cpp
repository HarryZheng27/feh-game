//
// Created by harry on 11/24/2026.
//

#include "BoxRenderer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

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

void BoxRenderer::drawRectangle() {
    const std::array<Vector2d, 4> points = collider->getPoints();
    // find max and min y coords of current rectangle
    float top = points[0].y, bottom = points[0].y;
    for (const Vector2d &point : points) {
        top = std::min(top, point.y);
        bottom = std::max(bottom, point.y);
    }

    // find max and min x coords of each line from minY and maxY
    const int firstRow = std::max(0, static_cast<int>(std::ceil(top)));
    const int lastRow = std::min(LCD_HEIGHT - 1, static_cast<int>(std::floor(bottom)));
    for (int row = firstRow; row <= lastRow; ++row) {
        float left = std::numeric_limits<float>::max();
        float right = std::numeric_limits<float>::lowest();
        for (int i = 0; i < 4; ++i) {
            const Vector2d a = points[i];
            const Vector2d b = points[(i + 1) % 4];
            // if the 2 points are both below or both above the current row then don't calculate.
            if ((a.y <= row) != (b.y <= row)) {
                //intercept
                const float x = a.x + (row - a.y) * (b.x - a.x) / (b.y - a.y);
                left = std::min(left, x);
                right = std::max(right, x);
            }
        }

        // clip to screen edges and draw
        const int leftPixel = std::max(0, static_cast<int>(std::lround(std::max(left, -1.0f))));
        const int rightPixel = std::min(LCD_WIDTH - 1, static_cast<int>(std::lround(std::min(right, static_cast<float>(LCD_WIDTH)))));
        if (leftPixel <= rightPixel) {
            LCD.DrawLine(leftPixel, row, rightPixel, row);
        }
    }
}

void BoxRenderer::tick() {
    // sprites are drawn from the top-left corner, collider pos is the center and size is half-extents
    const Vector2d pos = collider->getPos();
    const Vector2d size = collider->getSize();
    const int left = static_cast<int>(pos.x - size.x);
    const int top = static_cast<int>(pos.y - size.y);

    switch (renderType) {
        case RendererType::DEFAULT:
            LCD.SetFontColor(PURPLE);
            drawRectangle();
            break;
        case RendererType::COLLIDER_COLORED:
            LCD.SetFontColor(color);
            drawRectangle();
            break;
        case RendererType::COLLIDER_WITH_SPRITE:
            sprite.Draw(left, top);
            break;
        case RendererType::COLLIDER_WITH_ANIMATION:
            sprites[animationCount].Draw(left, top);
            if (animating && ++delayCount >= frameDelay) {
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