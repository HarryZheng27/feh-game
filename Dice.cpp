#include "Dice.h"
#include <algorithm>
#include "FEHRandom.h"
#include "FEHImages.h"
#include "globals.h"
#include <string>

static const float HALF_SIZE = 7.0;
static const float RESTITUTION = 0.4;
static const float FRICTION = 0.4;

static FEHImage loadSprite(const char *path) {
    FEHImage img;
    img.Open(path);
    return img;
}

static std::vector<FEHImage> loadFaces(const PlayerUpgrades &upgrades) {
    std::vector<FEHImage> images;
    for (int i = 0; i < 6; i++) {
        std::string path = "DicePipsPNG/pip" + std::to_string(upgrades.faceValues[i]) + ".png";
        images.push_back(loadSprite(path.c_str()));
    }
    return images;
}

static RectangleCollider *addCollider(float x, float y, PhysicsObject *physics) {
    gameplay.colliders.push_back(std::make_unique<RectangleCollider>(
        Vector2d(HALF_SIZE, HALF_SIZE), Vector2d(x, y), physics, RESTITUTION, FRICTION, 0));
    return gameplay.colliders.back().get();
}

Dice::Dice(float x, float y, const PlayerUpgrades &upgrades) 
: physics(x, y, 1, true), 
collider(addCollider(x, y, &physics)), 
renderer(*collider, loadFaces(upgrades)) {
    for (int i = 0; i < 6; i++) {
        faces[i].dots = upgrades.faceValues[i];
    }
    renderer.setAnimating(false);
    renderer.setFramesPerAnimation(9);
    exploded = false;
    lastRoll = -1;
}

Dice::~Dice() {
    for (int i = 0; i < gameplay.colliders.size(); i++) {
        if (gameplay.colliders[i].get() == collider) {
            gameplay.colliders.erase(gameplay.colliders.begin() + i);
            break;                                        
        }
    }
}

void Dice::tick() {
    physics.tick();
    renderer.tick();
    if (rolling) {
        // magic number; i have no idea why 5.9 is the number that works it just is don't ask, fix when collision is fixed 
        if (physics.getVelocity().getMagnitude() < GRAVITY_CONSTANT * 5.9) {
            restTicks++;
        } else {
            restTicks = 0;
        }
    }
}

void Dice::launch(Vector2d v) {
    physics.setVelocity(v);
    rolling = true;
    restTicks = 0;
    fuseTicks = -1;
    renderer.setAnimating(true);
}

int Dice::roll() {
    int rInt = Random.RandInt() % 6;
    renderer.setAnimating(false);
    renderer.setFrame(rInt);
    lastRoll = faces[rInt].dots;
    return lastRoll;
}

bool Dice::atRest() {
    if (rolling && restTicks >= 30) {
        rolling = false;
        return true;
    }
    return false;
}

Vector2d Dice::getPos() {
    return collider->getPos();
}

void Dice::explode(int size) {
    exploded = true;
}

bool Dice::isExploded() {
    return exploded;
}

void Dice::lightFuse(int ticks) {
    fuseTicks = ticks;
}

bool Dice::fuseFinished() {
    if (fuseTicks < 0) {
        return false;
    }
    if (fuseTicks > 0) {
        fuseTicks--;
        return false;
    }
    fuseTicks = -1;
    return true;
}

int Dice::getLastRoll() {
    return lastRoll;
}