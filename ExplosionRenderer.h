#pragma once
#include "Vector2d.h"

class ExplosionRenderer {
    public:
    // constructor opens explosion images
    ExplosionRenderer();
    // plays the explosion of YxY size, at x, y
    void Tick(int size, Vector2d pos);
    void Create(int size, Vector2d pos);
    int frameCount = 0;
    int animationCount = 0;
};