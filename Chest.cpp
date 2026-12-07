#include "Chest.h"
#include "globals.h"

Chest::Chest(int iLeft, int iTop) {
    left = iLeft;
    top = iTop;
}

void Chest::draw(FEHImage *frames) {
    if (opened && !isOpening()) {
        return;
    }
    int frame = opened ? openTicks / CHEST_TICKS_PER_FRAME : 0;
    if (frame >= CHEST_FRAMES) {
        frame = CHEST_FRAMES - 1;
    }
    frames[frame].Draw(left - CHEST_OFFSET_X + shakeOffsetX, top - CHEST_OFFSET_Y + shakeOffsetY);
}

bool Chest::tryOpen(Ground &ground) {
    if (opened) {
        return false;
    }
    int solid = 0;
    for (int y = top; y < top + CHEST_HEIGHT; y++) {
        for (int x = left; x < left + CHEST_WIDTH; x++) {
            if (ground.isSolid(x, y)) {
                solid++;
            }
        }
    }
    if (solid * 10 > CHEST_WIDTH * CHEST_HEIGHT) {
        return false;
    } else {
        opened = true;
        openTicks = 0;
        return true;
    }
}

void Chest::moveUp(int distance) {
    this->top -= distance;
}

void Chest::tick() {
    if (isOpening()) {
        openTicks++;
    }
}

bool Chest::isOpening() {
    return opened && openTicks < CHEST_FRAMES * CHEST_TICKS_PER_FRAME;
}