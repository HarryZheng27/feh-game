#include <ExplosionRenderer.h>
#include <FEHImages.h>

static int const FRAME_DELAY = 5;

static std::vector<FEHImage> activeImages;

static FEHImage loadSprite(char path[]) {
    FEHImage img;
    img.Open(path);
    return img;
}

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

ExplosionRenderer::ExplosionRenderer() {
    openExplosions();
}

void ExplosionRenderer::Create(int size, Vector2d pos) {
    activeImages[0].Draw(pos.x, pos.y);
}

void ExplosionRenderer::Tick(int size, Vector2d pos) {
    if (frameCount < FRAME_DELAY) {
        frameCount++;
        activeImages[animationCount].Draw(pos.x, pos.y);
    } else {
        if (animationCount < activeImages.size()) {
            animationCount++;
            activeImages[animationCount].Draw(pos.x, pos.y);
        }
    }
}