/**
 * @brief Implementation of Dice.h, see Dice.h for documentation
 */

#include "Dice.h"
#include <algorithm>
#include "FEHRandom.h"
#include "FEHImages.h"
#include "globals.h"
#include <string>

static const float HALF_SIZE = 10.0; // half size of the die
static const float RESTITUTION = 0.4; // bounciness
static const float FRICTION = 0.4; // coefficient of friction
static const unsigned int FACE_COLOR = WHITE; // face color
static const float DOT_SPACING = 5.0; //how far away dots are from center
static const int TICKS_PER_FACE = 9; // how fast the faces flicker while the die is rolling

// fuse blinking
static const unsigned int FUSE_COLOR = 0xFF3030; // face color when blinkinig
static const int SLOWEST_BLINK_TICKS = 12; // ticks between blinks when the fuse is first lit
static const int FASTEST_BLINK_TICKS = 2;  // ticks between blinks right before it explodes

/**
 * @brief the dot texture, loaded once and shared by every die
 * @return the die image
 * @author Harry Zheng
 */
static const FEHImage &dotSprite() {
    static const FEHImage dot("assets/dice_dot.png");
    return dot;
}

/**
 * @brief lays out dots like a real die face, as features so they spin with the die
 * @param count how many dots, 1-6 are standard faces
 * @return the dots as renderer features
 * @author Harry Zheng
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

/**
 * @brief creates a collider for a die and registers it
 * @param x starting x position
 * @param y starting y position
 * @param physics the physics object
 * @return pointer to the collider
 * @author Dylan Walerius
 */
static RectangleCollider *addCollider(float x, float y, PhysicsObject *physics) {
    gameplay.colliders.push_back(std::make_unique<RectangleCollider>(
        Vector2d(HALF_SIZE, HALF_SIZE), Vector2d(x, y), physics, RESTITUTION, FRICTION, 0));
    return gameplay.colliders.back().get();
}

// implementation of constructor
Dice::Dice(float x, float y, const PlayerUpgrades &upgrades) : physics(x, y, 1, true), collider(addCollider(x, y, &physics)), renderer(*collider, FACE_COLOR, {})
{
    for (int i = 0; i < 6; i++) {
        faces[i].dots = upgrades.faceValues[i];
    }
    showFace(0);
    exploded = false;
    lastRoll = -1;
}

// implementation of remove dice
Dice::~Dice() {
    for (int i = 0; i < gameplay.colliders.size(); i++) {
        if (gameplay.colliders[i].get() == collider) {
            gameplay.colliders.erase(gameplay.colliders.begin() + i);
            break;                                        
        }
    }
}

// implementation of tick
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
        // constant tuned by testing
        if (physics.getVelocity().getMagnitude() < GRAVITY_CONSTANT * 5.9) {
            restTicks++;
        } else {
            restTicks = 0;
        }
    }
}

// implementation of launch
void Dice::launch(Vector2d v) {
    physics.setVelocity(v);
    rolling = true;
    restTicks = 0;
    fuseTicks = -1;
}

// implementation of roll
int Dice::roll() {
    int rInt = Random.RandInt() % 6;
    showFace(rInt);
    lastRoll = faces[rInt].dots;
    return lastRoll;
}

// implementation of atRest
bool Dice::atRest() {
    if (rolling && restTicks >= 30) {
        rolling = false;
        return true;
    }
    return false;
}

// implementation of getPos
Vector2d Dice::getPos() {
    return collider->getPos();
}

// implementation of explode
void Dice::explode(int size) {
    exploded = true;
}

// implementation of isExploded
bool Dice::isExploded() {
    return exploded;
}

// implementation of lightFuse
void Dice::lightFuse(int ticks) {
    fuseTicks = ticks;
    fuseLength = ticks;
    ticksSinceBlink = 0;
    blinkOn = false;
}

// implementation of fuseFinished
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

// implementation of getLastRoll
int Dice::getLastRoll() {
    return lastRoll;
}

// implementation of showFace
void Dice::showFace(const int index) {
    shownFace = index;
    faceTicks = 0;
    renderer.setFeatures(dotsFor(faces[index].dots));
}
