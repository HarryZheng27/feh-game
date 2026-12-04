#include "Ground.h"
#include "FEHLCD.h"

static const int GROUND_TOP = 120;
static const int GROUND_WIDTH = LCD_WIDTH;
static const int GROUND_HEIGHT = LCD_HEIGHT - GROUND_TOP;
static const int START_HEALTH = 50;

Ground::Ground() {
    voxels.assign(GROUND_HEIGHT * GROUND_WIDTH, GroundVoxel{START_HEALTH});
}

bool Ground::isSolid(int x, int y) {
    int index = (y - GROUND_TOP) * GROUND_WIDTH + x;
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
                LCD.DrawPixel(col, row + GROUND_TOP);
            }
        }
    }
}