/**
 * @brief In-run upgardes picked from chests
 * @author Dylan Walerius
 */
#pragma once

static const int MIN_PIPS = 1;
static const int MAX_PIPS = 9;

/**
 * @brief every upgrade that can come out of a chest during a run
 * The first three are reusuable and act immediately
 * UPGRADE_COUNT is used to size arrays
 */
enum UpgradeType {
    EXTRA_DICE_UPGRADE, PIP_UP_UPGRADE, PIP_DOWN_UPGRADE, SNAKE_EYES_UPGRADE, 
    LUCKY_THREES_UPGRADE, ODD_TODD_UPGRADE, EVEN_STEVEN_UPGRADE, HIGH_FIVE_UPGRADE,
    DEUCE_DRILL_UPGRADE, QUAKE_UPGRADE, SIX_PACK_UPGRADE, METEOR_UPGRADE,
    LAST_STAND_UPGRADE, DOUBLES_UPGRADE, PROSPECTOR_UPGRADE, DEPTH_CHARGE_UPGRADE,
    UPGRADE_COUNT
};

/**
 * @brief text for one upgrade
 * @param label the text shown on the chest popup
 * @param tag short code shown on the right side of the screen
 */
struct UpgradeInfo {
    const char *label;
    const char *tag;
};

// text for every upgrade in the same order as the enum, popup label + tag
static const UpgradeInfo UPGRADE_INFO[UPGRADE_COUNT] {
    {"+3 Dice", ""}, {"Pip Up a face", ""}, {"Pip Down, +5 dice", ""},
    {"1: Refund the die", "SE"}, {"3: Triple damage", "L3"}, {"Odd: 1.5x radius", "OD"},
    {"Even: 2x damage", "EV"}, {"5: Next die 2x damage", "H5"}, {"2: Deep thin drill", "DD"},
    {"4: Wide quake blast", "QK"}, {"6: Six mini blasts", "6P"}, {"7+: Huge meteor", "7+"},
    {"Last die: 3x damage", "LS"}, {"Same roll twice: 2x dmg", "DB"}, {"Chests give +2 dice", "PR"},
    {"Dig 15 rows: +1 dice", "DC"}
};

/**
 * @brief the upgrades owned dudring one run. the face values of their die,
 * and the math for how the upgrades affect the explosion
 */
struct PlayerUpgrades {
    // these are the values of the faces of your die
    int faceValues[6] = {1, 2, 3, 4, 5, 6};

    bool owned[UPGRADE_COUNT] = {};

    bool highFiveCharged = false; // used for high five
    int lastRoll = 0; // used for doubles

    /**
     * @brief checks whether an upgrade has been picked this run
     * @param type the upgrade to check
     * @return true if owned
     */
    bool has(UpgradeType type) {
        return owned[type];
    }

    /**
     * @brief checks whether any face of the die is between low and high
     * @param low the low value of the range
     * @param high the high value of the range
     * @return true if the die has a face between low and high
     */
    bool anyFace(int low, int high) {
        for (int value : faceValues) {
            if (value >= low && value <= high) {
                return true;
            }
        }
        return false;
    }

    /**
     * @brief decides whether an upgrade is allowed to show up in a chest
     * Pip up and pip down need a legal face, meteor needs 7+, one-time upgrades not shown twice
     * @return true if the upgrade can be offered
     */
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

    /**
     * @brief raises one face by one pip, up to 9
     * @param face index of the face (0-5)
     * @return false if the face was already maxed, true otherwise
     */
    bool pipUp(int face) {
        if (faceValues[face] >= MAX_PIPS) {
            return false;
        }
        faceValues[face]++;
        return true;
    }

    /**
     * @brief lowers one face by one pip, down to 1
     * @param face index of the face (0-5)
     * @return false if the face is already at the minimum, true otherwise
     */
    bool pipDown(int face) {
        if (faceValues[face] <= MIN_PIPS) {
            return false;
        }
        faceValues[face]--;
        return true;
    }

    /**
     * @brief multiplies together every damage upgrade multiplier
     * @param roll the number rolled
     * @param lastDie true if no die are left
     * @return the total damage multiplier
     */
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

    /**
     * @brief multiplies together every radius upgrade multiplier
     * @param roll the number rolled
     * @return the total radius multiplier
     */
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

    /**
     * @brief how much wider or narrower the blast is for this roll
     * @param roll the number rolled
     * @return the width multiplier
     */
    float widthMultiplier(int roll) {
        if (has(QUAKE_UPGRADE) && roll == 4) {
            return 2;
        }
        if (has(DEUCE_DRILL_UPGRADE) && roll == 2) {
            return 0.6;
        }
        return 1;
    }

    /**
     * @brief how much deeper or shallower the blast is for this roll
     * @param roll the number rolled
     * @return the height multiplier
     */
    float heightMultiplier(int roll) {
        if (has(QUAKE_UPGRADE) && roll == 4) {
            return 0.6;
        }
        if (has(DEUCE_DRILL_UPGRADE) && roll == 2) {
            return 2;
        }
        return 1;
    }

    /**
     * updates the upgrades that remember the last roll
     * @param roll the number rolled
     */
    void finishRoll(int roll) {
        highFiveCharged = has(HIGH_FIVE_UPGRADE) && roll == 5;
        lastRoll = roll;
    }
};