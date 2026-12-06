#pragma once

static const int MAX_UPGRADE_LEVEL = 10;

struct PermanentPlayerUpgrades {
    int damagePerPipsLevel;
    int explosionRadiusLevel;
    int starterDicePerRunLevel;
    int coins;

    int damagePerPip() {
        return 20 + 5 * damagePerPipsLevel;
    }

    int blastRadius() {
        return 20 + 3 * explosionRadiusLevel;
    }

    int starterDicePerRun() {
        return 10 + 1 * starterDicePerRunLevel;
    }

    static int upgradeCost(int level) {
        return 100 * (level + 1);
    }

    bool buy(int &level) {
        if (level >= MAX_UPGRADE_LEVEL || coins < upgradeCost(level)) {
            return false;
        }
        coins -= upgradeCost(level);
        level++;
        return true;
    }
};

