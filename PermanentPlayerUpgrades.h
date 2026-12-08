/**
 * @brief Permanent shop upgrades
 * @author Dylan Walerius and Harry Zheng
 */
#pragma once
#include <cmath>

static const int MAX_UPGRADE_LEVEL = 30;

/**
 * @brief the shop upgrade levels and the coins player has
 * @author Dylan Walerius and Harry Zheng
 */
struct PermanentPlayerUpgrades {
    int damagePerPipsLevel;
    int explosionRadiusLevel;
    int starterDicePerRunLevel;
    int coinMultiplierLevel;
    int coins;

    /**
     * @brief damage per pip rolled at current damage level
     * @return damage per pip
     * @author Dylan Walerius
     */
    int damagePerPip() {
        return 20 + 4 * damagePerPipsLevel;
    }

    /**
     * @brief blast radius rolled at current radius level
     * @return radius
     * @author Dylan Walerius
     */
    int blastRadius() {
        return 20 + 3 * explosionRadiusLevel;
    }

    /**
     * @brief starter dice at current dice level
     * @return number of starter dice
     * @author Dylan Walerius
     */
    int starterDicePerRun() {
        return 20 + 1 * starterDicePerRunLevel;
    }

    /**
     * @brief coins multiplier
     * @return the multiplier
     * @author Harry Zheng
     */
    int coinMultiplier() {
        return 1+coinMultiplierLevel;
    }

    /**
     * @brief price of next damage, radius, or dice level
     * @param level the current level
     * @return cost of upgrade
     * @author Dylan Walerius
     */
    static int upgradeCost(int level) {
        return 100 * (level + 1);
    }

    /**
     * @brief price of next coin multiplier level
     * @param level the current level
     * @return cost
     * @author Harry Zheng
     */
    static int upgradeMultiplierCost(int level) {
        return static_cast<int>(750*pow(1.75, level));
    }

    /**
     * @brief buys one level if the player has enough coins
     * @param level the level to raise
     * @param isMultiplier true for the coin multiplier upgrade
     * @return true if purchase went through, false otherwise
     * @author Dylan Walerius and Harry Zheng
     */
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

