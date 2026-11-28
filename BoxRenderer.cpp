//
// Created by harry on 11/24/2026.
//

#include "BoxRenderer.h"

BoxRenderer::BoxRenderer(const RectangleCollider &collider) : collider(collider) {
    renderType = RendererType::DEFAULT;
}

BoxRenderer::BoxRenderer(const RectangleCollider &collider, const FEHImage sprite) : collider(collider), sprite(sprite) {
    renderType = RendererType::COLLIDER_WITH_SPRITE;
}

BoxRenderer::BoxRenderer(const RectangleCollider &collider, const unsigned int color) : collider(collider), color(color) {
    renderType = RendererType::COLLIDER_COLORED;
}

BoxRenderer::BoxRenderer(const RectangleCollider &collider, const std::vector<FEHImage> &sprites) : collider(collider), sprites((sprites)){
    renderType = RendererType::COLLIDER_WITH_ANIMATION;
}

void BoxRenderer::tick() {
    switch (renderType) {
        case RendererType::DEFAULT:
            LCD.SetFontColor(PURPLE);
            LCD.FillRectangle(collider.getPos().x, collider.getPos().y, collider.getSize().x, collider.getSize().y);
            break;
        case RendererType::COLLIDER_COLORED:
            LCD.SetFontColor(color);
            LCD.FillRectangle(collider.getPos().x, collider.getPos().y, collider.getSize().x, collider.getSize().y);
            break;
        case RendererType::COLLIDER_WITH_SPRITE:
            sprite.Draw(collider.getPos().x, collider.getPos().y);
            break;
        case RendererType::COLLIDER_WITH_ANIMATION:
            sprites[animationCount].Draw(collider.getPos().x, collider.getPos().y);
            if (++animationCount >= sprites.size()) {
                animationCount = 0;
            }
            break;
    }
}
