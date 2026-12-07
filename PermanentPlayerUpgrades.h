#pragma once
#include <cmath>

static const int MAX_UPGRADE_LEVEL = 30;

// stores levels, these get saved to a file
struct PermanentPlayerUpgrades {
    int damagePerPipsLevel;
    int explosionRadiusLevel;
    int starterDicePerRunLevel;
    int coinMultiplierLevel;
    int coins;

    int damagePerPip() {
        return 20 + 5 * damagePerPipsLevel;
    }

    int blastRadius() {
        return 20 + 3 * explosionRadiusLevel;
    }

    int starterDicePerRun() {
        return 20 + 1 * starterDicePerRunLevel;
    }

    int coinMultiplier() {
        return 1+coinMultiplierLevel;
    }

    static int upgradeCost(int level) {
        return 100 * (level + 1);
    }

    static int upgradeMultiplierCost(int level) {
        return static_cast<int>(750*pow(1.75, level));
    }

    bool buy(int &level, bool isMultiplier) {
        int cost = isMultiplier ? upgradeMultiplierCost(level) : upgradeCost(level);
        if (level >= MAX_UPGRADE_LEVEL || coins < cost) {
            return false;
        }
        coins -= cost;
        level++;
        return true;
    }
};

