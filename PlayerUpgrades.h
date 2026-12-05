#pragma once

static const int MIN_PIPS = 1;
static const int MAX_PIPS = 9;

struct PlayerUpgrades {
    int faceValues[6] = {1, 2, 3, 4, 5, 6};

    bool luckyThrees = false;

    bool pipUp(int face) {
        if (faceValues[face] >= MAX_PIPS) {
            return false;
        }
        faceValues[face]++;
        return true;
    }
};