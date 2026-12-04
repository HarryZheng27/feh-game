#pragma once
#include "vector"
#include "Vector2d.h"

struct GroundVoxel {
    int health = 0;
};

class Ground {
    public:
        Ground();
        void damage(Vector2d center, float radius, int amount);
        bool isSolid(int x, int y);
        void draw();
    private:
        std::vector<GroundVoxel> voxels;
};