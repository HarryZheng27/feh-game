#pragma once
#include "FEHImages.h"
#include "Ground.h"

static const int CHEST_WIDTH = 28;
static const int CHEST_HEIGHT = 20;
static const int CHEST_OFFSET_X = 2;
static const int CHEST_OFFSET_Y = 12;

class Chest {
    public:
        Chest(int left, int top);
        void draw(FEHImage &image);
        bool tryOpen(Ground &ground);
        void moveUp(int distance);
    private:
        int left;
        int top;
        bool opened = false;
};