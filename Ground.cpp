#include "Ground.h"
#include "FEHLCD.h"
#include <math.h>

static const int START_HEALTH = 50;

Ground::Ground() {
    voxels.assign(GROUND_HEIGHT * GROUND_WIDTH, GroundVoxel{START_HEALTH});
}

bool Ground::isSolid(int x, int y) {
    int col = x - GROUND_LEFT;
    int row = y - GROUND_TOP;
    int index = row * GROUND_WIDTH + col;
    if (col < 0 || col >= GROUND_WIDTH || row < 0 || row >= GROUND_HEIGHT) {
        return false;
    }
    return voxels[index].health > 0;
}

void Ground::draw() {
    LCD.SetFontColor(DIMGRAY);
    for (int row = 0; row < GROUND_HEIGHT; row++) {
        for (int col = 0; col < GROUND_WIDTH; col++) {
            int index = row * GROUND_WIDTH + col;
            GroundVoxel currentGV = voxels[index];
            if (currentGV.health <= 0) {
                
            } else {
                // these need changing if we have voxels with different health amounts
                if (currentGV.health > 33) {
                    LCD.SetFontColor(0x008000);
                } else if (currentGV.health > 16) {
                    LCD.SetFontColor(0xFFD700);
                } else {
                    LCD.SetFontColor(0xFF2C2C);
                }
                LCD.DrawPixel(col + GROUND_LEFT, row + GROUND_TOP);
            }
        }
    }
}

int Ground::damage(Vector2d center, float radius, int amount) {
    int voxelsDestroyed = 0;
    for (int row = 0; row < GROUND_HEIGHT; row++) {
        for (int col = 0; col < GROUND_WIDTH; col++) {
            int index = row * GROUND_WIDTH + col;
            float dx = col + GROUND_LEFT - center.x;
            float dy = (row + GROUND_TOP) - center.y;
            float distance = pow(dx*dx + dy*dy, 0.5);
            bool wasSolid = voxels[index].health > 0;
            if (distance < radius) {
                voxels[index].health -= amount * (1 - distance / radius);
                if (wasSolid && voxels[index].health <= 0) {
                    voxelsDestroyed++;
                }
            }
        }
    }
    return voxelsDestroyed;
}