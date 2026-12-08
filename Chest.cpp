/**
 * @file Chest.cpp
 * @brief Implementation of Chest.h, see Chest.h for documentation
 */

#include "Chest.h"
#include "globals.h"

// constructs the chest
Chest::Chest(int iLeft, int iTop) {
    left = iLeft;
    top = iTop;
}

// picks the frame from how long the chest has been opened, then draws it with the screen shake offset
void Chest::draw(FEHImage *frames) {
    // dont draw once opened and no longer animating
    if (opened && !isOpening()) {
        return;
    }
    // if opened it sets it to the correct frame of the animation, otherwise sets it to the first frame
    int frame = opened ? openTicks / CHEST_TICKS_PER_FRAME : 0;
    // safety check because of a bug that happened
    if (frame >= CHEST_FRAMES) {
        frame = CHEST_FRAMES - 1;
    }
    // draws the chest of the current frame (if animating)
    frames[frame].Draw(left - CHEST_OFFSET_X + shakeOffsetX, top - CHEST_OFFSET_Y + shakeOffsetY);
}

// starts opening the chest if 90% of the ground around it is gone
bool Chest::tryOpen(Ground &ground) {
    if (opened) {
        return false;
    }
    int solid = 0;
    // gets each pixel covering the chests dimensions
    for (int y = top; y < top + CHEST_HEIGHT; y++) {
        for (int x = left; x < left + CHEST_WIDTH; x++) {
            if (ground.isSolid(x, y)) {
                solid++;
            }
        }
    }
    // if more than 10% remains, returns false
    if (solid * 10 > CHEST_WIDTH * CHEST_HEIGHT) {
        return false;
    } else {
        opened = true;
        openTicks = 0;
        return true;
    }
}

// adjusts the top private member of the chest based on the distance passed in
void Chest::moveUp(int distance) {
    this->top -= distance;
}

// only counts up when chest is opening for animation
void Chest::tick() {
    if (isOpening()) {
        openTicks++;
    }
}

// returns true if its open and in animation
bool Chest::isOpening() {
    return opened && openTicks < CHEST_FRAMES * CHEST_TICKS_PER_FRAME;
}