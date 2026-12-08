/**
 * @brief saving and loading progress
 * @author Dylan Walerius
 */
#pragma once
#include "PermanentPlayerUpgrades.h"
#include "Stats.h"

/**
 * @brief writes the shop levels, coins and lifetime stats to savegame.txt
 * @param upgrades the permanent upgrades to save
 * @param stats the stats to save
 */
void saveGame(PermanentPlayerUpgrades &upgrades, Stats &stats);

/**
 * @brief reads savegame.txt and loads the shop levels, coins, and lifetime stats
 * @param upgrades the permanent upgrades to read in to
 * @param stats the stats to read in to
 */
void loadGame(PermanentPlayerUpgrades &upgrades, Stats &stats);