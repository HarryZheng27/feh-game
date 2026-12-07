#pragma once

static const int MIN_PIPS = 1;
static const int MAX_PIPS = 9;

// these are the upgrades you get in a run
enum UpgradeType {
    EXTRA_DICE_UPGRADE, PIP_UP_UPGRADE, PIP_DOWN_UPGRADE, SNAKE_EYES_UPGRADE, 
    LUCKY_THREES_UPGRADE, ODD_TODD_UPGRADE, EVEN_STEVEN_UPGRADE, HIGH_FIVE_UPGRADE,
    DEUCE_DRILL_UPGRADE, QUAKE_UPGRADE, SIX_PACK_UPGRADE, METEOR_UPGRADE,
    LAST_STAND_UPGRADE, DOUBLES_UPGRADE, PROSPECTOR_UPGRADE, DEPTH_CHARGE_UPGRADE,
    UPGRADE_COUNT
};

struct UpgradeInfo {
    const char *label;
    const char *tag;
};

// holds pop up labels
static const UpgradeInfo UPGRADE_INFO[UPGRADE_COUNT] {
    {"+3 Dice", ""}, {"Pip Up a face", ""}, {"Pip Down, +5 dice", ""},
    {"1: Refund the die", "SE"}, {"3: Triple damage", "L3"}, {"Odd: 1.5x radius", "OD"},
    {"Even: 2x damage", "EV"}, {"5: Next die 2x damage", "H5"}, {"2: Deep thin drill", "DD"},
    {"4: Wide quake blast", "QK"}, {"6: Six mini blasts", "6P"}, {"7+: Huge meteor", "7+"},
    {"Last die: 3x damage", "LS"}, {"Same roll twice: 2x dmg", "DB"}, {"Chests give +2 dice", "PR"},
    {"Dig 15 rows: +1 dice", "DC"}
};

struct PlayerUpgrades {
    // these are the values of the faces of your die
    int faceValues[6] = {1, 2, 3, 4, 5, 6};

    bool owned[UPGRADE_COUNT] = {};

    bool highFiveCharged = false; // used for high five
    int lastRoll = 0; // used for doubles

    bool has(UpgradeType type) {
        return owned[type];
    }

    // returns true if there is some face between the high and low values
    bool anyFace(int low, int high) {
        for (int value : faceValues) {
            if (value >= low && value <= high) {
                return true;
            }
        }
        return false;
    }

    // decides what can appear in a chest
    bool canOffer(UpgradeType type) {
        if (type == PIP_UP_UPGRADE) {
            return anyFace(MIN_PIPS, MAX_PIPS - 1);
        }
        if (type == PIP_DOWN_UPGRADE) {
            return anyFace(MIN_PIPS + 1, MAX_PIPS);
        }
        if (type == METEOR_UPGRADE && !anyFace(7, MAX_PIPS)) {
            return false;
        }
        return type < SNAKE_EYES_UPGRADE || !owned[type];
    }

    bool pipUp(int face) {
        if (faceValues[face] >= MAX_PIPS) {
            return false;
        }
        faceValues[face]++;
        return true;
    }

    bool pipDown(int face) {
        if (faceValues[face] <= MIN_PIPS) {
            return false;
        }
        faceValues[face]--;
        return true;
    }

    float damageMultiplier(int roll, bool lastDie) {
        float multiplier = 1;
        if (has(LUCKY_THREES_UPGRADE) && roll == 3) {
            multiplier *= 3;
        }
        if (has(EVEN_STEVEN_UPGRADE) && roll % 2 == 0) {
            multiplier *= 2;
        }
        if (highFiveCharged) {
            multiplier *= 2;
        }
        if (has(DEUCE_DRILL_UPGRADE) && roll == 2) {
            multiplier *= 2;
        }
        if (has(QUAKE_UPGRADE) && roll == 4) {
            multiplier *= 1.25;
        }
        if (has(METEOR_UPGRADE) && roll >= 7) {
            multiplier *= 1.5;
        }
        if (has(LAST_STAND_UPGRADE) && lastDie) {
            multiplier *= 3;
        }
        if (has(DOUBLES_UPGRADE) && roll == lastRoll) {
            multiplier *= 2;
        }
        return multiplier;
    }

    float radiusMultiplier(int roll) {
        float multiplier = 1;
        if (has(ODD_TODD_UPGRADE) && roll % 2 != 0) {
            multiplier *= 1.5;
        }
        if (has(METEOR_UPGRADE) && roll >= 7) {
            multiplier *= 1.5;
        }
        return multiplier;
    }

    float widthMultiplier(int roll) {
        if (has(QUAKE_UPGRADE) && roll == 4) {
            return 2;
        }
        if (has(DEUCE_DRILL_UPGRADE) && roll == 2) {
            return 0.6;
        }
        return 1;
    }

    float heightMultiplier(int roll) {
        if (has(QUAKE_UPGRADE) && roll == 4) {
            return 0.6;
        }
        if (has(DEUCE_DRILL_UPGRADE) && roll == 2) {
            return 2;
        }
        return 1;
    }

    void finishRoll(int roll) {
        highFiveCharged = has(HIGH_FIVE_UPGRADE) && roll == 5;
        lastRoll = roll;
    }
};