#include "Dice.h"
#include <algorithm>
#include "FEHRandom.h"
#include "FEHImages.h"
#include "globals.h"
#include <string>

static const float HALF_SIZE = 10.0;
static const float RESTITUTION = 0.4;
static const float FRICTION = 0.4;
static const unsigned int FACE_COLOR = WHITE;
static const float DOT_SPACING = 5.0; //how far away dots are from center
static const int TICKS_PER_FACE = 9; // how fast the faces flicker while the die is rolling

// fuse blinking
static const unsigned int FUSE_COLOR = 0xFF3030;
static const int SLOWEST_BLINK_TICKS = 12; // ticks between blinks when the fuse is first lit
static const int FASTEST_BLINK_TICKS = 2;  // ticks between blinks right before it explodes

/**
 * the dot texture, loaded once and shared by every die
 */
static const FEHImage &dotSprite() {
    static const FEHImage dot("assets/dice_dot.png");
    return dot;
}

/**
 * lays out dots like a real die face, as features so they spin with the die
 * @param count how many dots, 1-6 are standard faces
 */
static std::vector<RenderedFeature> dotsFor(const int count) {
    const float s = DOT_SPACING;
    std::vector<Vector2d> spots;
    if (count % 2 == 1) {
        spots.push_back({0, 0}); // odd counts get a center dot
    }
    if (count >= 2) {
        spots.push_back({-s, -s}); // 2 and 3 have the diagonal
        spots.push_back({s, s});
    }
    if (count >= 4) {
        spots.push_back({s, -s}); // 4 and 5 have the other diagonal
        spots.push_back({-s, s});
    }
    if (count >= 6) {
        spots.push_back({-s, 0}); // 6 has the left and right middle dots
        spots.push_back({s, 0});
    }
    if (count >= 8) {
        spots.push_back({0, -s}); // 8 has the top and bottom middle dots
        spots.push_back({0, s});
    }

    std::vector<RenderedFeature> dots;
    for (const Vector2d &spot : spots) {
        dots.push_back({dotSprite(), spot, Vector2d(4.0, 4.0)});
    }
    return dots;
}

static RectangleCollider *addCollider(float x, float y, PhysicsObject *physics) {
    gameplay.colliders.push_back(std::make_unique<RectangleCollider>(
        Vector2d(HALF_SIZE, HALF_SIZE), Vector2d(x, y), physics, RESTITUTION, FRICTION, 0));
    return gameplay.colliders.back().get();
}

Dice::Dice(float x, float y, const PlayerUpgrades &upgrades) : physics(x, y, 1, true), collider(addCollider(x, y, &physics)), renderer(*collider, FACE_COLOR, {})
{
    for (int i = 0; i < 6; i++) {
        faces[i].dots = upgrades.faceValues[i];
    }
    showFace(0);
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
    if (rolling && ++faceTicks >= TICKS_PER_FACE) {
        showFace((shownFace + 1) % 6); // flicker through faces until it lands
    }
    if (fuseTicks > 0) {
        // blink time shrinks from slowest to fastest as fuse runs out
        const int blinkTicks = FASTEST_BLINK_TICKS + (SLOWEST_BLINK_TICKS - FASTEST_BLINK_TICKS) * fuseTicks / fuseLength;
        if (++ticksSinceBlink >= blinkTicks) {
            ticksSinceBlink = 0;
            blinkOn = !blinkOn;
            renderer.setColor(blinkOn ? FUSE_COLOR : FACE_COLOR);
        }
    }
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
}

int Dice::roll() {
    int rInt = Random.RandInt() % 6;
    showFace(rInt);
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
    fuseLength = ticks;
    ticksSinceBlink = 0;
    blinkOn = false;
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

void Dice::showFace(const int index) {
    shownFace = index;
    faceTicks = 0;
    renderer.setFeatures(dotsFor(faces[index].dots));
}
