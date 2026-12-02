#include "Dice.h"
#include "FEHRandom.h"

Dice::Dice(float x, float y) 
: physics(x, y, 1, true), 
collider(Vector2d(10, 10), Vector2d(10, 10), &physics, 0.7, 0.1, 0), 
renderer(collider) {
    for (int i = 0; i < 6; i++) {
        faces[i].dots = i + 1;
    }
}

void Dice::tick() {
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
}

int Dice::roll() {
    int rInt = Random.RandInt() % 6;
    return faces[rInt].dots;
}

bool Dice::atRest() {
    if (rolling && restTicks >= 30) {
        rolling = false;
        return true;
    }
}