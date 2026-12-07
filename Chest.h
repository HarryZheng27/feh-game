#pragma once
#include "FEHImages.h"
#include "Ground.h"

// dimensions of the sprite
static const int CHEST_WIDTH = 28;
static const int CHEST_HEIGHT = 20;
static const int CHEST_OFFSET_X = 2;
static const int CHEST_OFFSET_Y = 12;
static const int CHEST_FRAMES = 10;
static const int CHEST_TICKS_PER_FRAME = 6;

class Chest {
    public:
        Chest(int left, int top); 
        void draw(FEHImage *frames);
        bool tryOpen(Ground &ground);
        void tick();
        bool isOpening();
        void moveUp(int distance);
    private:
        int left;
        int top;
        bool opened = false;
        int openTicks = 0;
};