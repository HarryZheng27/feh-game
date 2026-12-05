#pragma once
#include "vector"
#include "Vector2d.h"

static const int GROUND_LEFT = 75;
static const int GROUND_WIDTH = 171;
static const int GROUND_TOP = 100;
static const int GROUND_HEIGHT = 120;

struct GroundVoxel {
    int health = 0;
};

class Ground {
    public:
        Ground();
        // returns number of voxels destroyed
        int damage(Vector2d center, float radius, int amount);
        bool isSolid(int x, int y);
        void draw();
    private:
        std::vector<GroundVoxel> voxels;
};