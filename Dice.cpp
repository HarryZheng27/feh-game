#include "Dice.h"
#include <algorithm>
#include "FEHRandom.h"
#include "FEHImages.h"
#include "globals.h"

static const float HALF_SIZE = 7.0;
static const float RESTITUTION = 0.7;
static const float FRICTION = 0.1;

static FEHImage loadSprite(char path[]) {
    FEHImage img;
    img.Open(path);
    return img;
}

static std::vector<FEHImage> loadFaces() {
    std::vector<FEHImage> images;
    images.push_back(loadSprite("DicePipsPNG/pip1.png"));
    images.push_back(loadSprite("DicePipsPNG/pip2.png"));
    images.push_back(loadSprite("DicePipsPNG/pip3.png"));
    images.push_back(loadSprite("DicePipsPNG/pip4.png"));
    images.push_back(loadSprite("DicePipsPNG/pip5.png"));
    images.push_back(loadSprite("DicePipsPNG/pip6.png"));
    return images;
}

static RectangleCollider *addCollider(float x, float y, PhysicsObject *physics) {
    collidersListGlobal.push_back(std::make_unique<RectangleCollider>(
        Vector2d(HALF_SIZE, HALF_SIZE), Vector2d(x, y), physics, RESTITUTION, FRICTION, 0));
    return collidersListGlobal.back().get();
}

Dice::Dice(float x, float y) 
: physics(x, y, 1, true), 
collider(addCollider(x, y, &physics)), 
renderer(*collider, loadFaces()) {
    for (int i = 0; i < 6; i++) {
        faces[i].dots = i + 1;
    }
    renderer.setAnimating(false);
    renderer.setFramesPerAnimation(9);
    exploded = false;
    lastRoll = -1;
}

Dice::~Dice() {
    for (int i = 0; i < collidersListGlobal.size(); i++) {
        if (collidersListGlobal[i].get() == collider) {   
            collidersListGlobal.erase(collidersListGlobal.begin() + i);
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