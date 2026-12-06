#pragma once
#include "Vector2d.h"

class ExplosionRenderer {
    public:
    ExplosionRenderer();
    void tick();
    void create(int size, Vector2d pos);
    Vector2d position;
    bool playing = false;
    int frameCount;
    int animationCount;
    int sizeSet;
};