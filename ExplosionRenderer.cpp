/**
 * @brief implementation of ExplosionRenderer.h, see ExplosionRenderer.h for documentation
 * @author Dylan Walerius
 */
#include <ExplosionRenderer.h>
#include <FEHImages.h>
#include "globals.h"

static constexpr int FRAME_DELAY = 3;
static constexpr int SPRITE_SIZE = 32;

static std::vector<FEHImage> activeImages; // vector of loaded images

/** 
 * @brief opens one image file
 * @param path the file path of the image
 * @return the opened image
 */
static FEHImage loadSprite(char path[]) {
    FEHImage img;
    img.Open(path);
    return img;
}

/**
 * @brief loads all 10 explosion frames into activeImages
 */
static void openExplosions() {
    FEHImage f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0001.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0002.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0003.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0004.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0005.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0006.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0007.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0008.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0009.png"));
    activeImages.push_back(loadSprite("ExplosionPNG/frame_0010.png"));
}

// implementation of constructor
ExplosionRenderer::ExplosionRenderer() {
    openExplosions();
    sizeSet = -1;
}

// implementation of create
void ExplosionRenderer::create(int size, Vector2d pos) {
    position = Vector2d(pos.x - SPRITE_SIZE / 2, pos.y - SPRITE_SIZE / 2);
    frameCount = 0;
    animationCount = 0;
    playing = true;
    sizeSet = size;
}

// implementation of tick
void ExplosionRenderer::tick() {
    if (!playing) {
        return;
    }

    activeImages[animationCount].Draw(position.x + shakeOffsetX, position.y + shakeOffsetY);
    if (++frameCount >= FRAME_DELAY) {
        frameCount = 0;
        if (++animationCount >= activeImages.size()) {
            playing = false;
        }
    }
}
