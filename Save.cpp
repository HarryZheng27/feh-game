/**
 * @brief implementation of Save.h, see Save.h for documentation
 * @author Dylan Walerius
 */
#include "Save.h"
#include <fstream>

static const char *SAVE_FILE = "savegame.txt";

// implementation of saveGame
void saveGame(PermanentPlayerUpgrades &upgrades, Stats &stats) {
    FILE *fptr = fopen(SAVE_FILE, "w");
    if (fptr == nullptr) {
        printf("Could not write to file.");
        return;
    }
    fprintf(fptr, "%d %d %d %d %d\n", upgrades.damagePerPipsLevel, upgrades.explosionRadiusLevel, upgrades.starterDicePerRunLevel, upgrades.coins, upgrades.coinMultiplierLevel);
    fprintf(fptr, "%d %d %d %d\n", stats.lifetime.diceThrown, stats.lifetime.blocksBlownUp, stats.lifetime.chestsOpened, stats.bestRun);
    fclose(fptr);
}

// inmplementation of loadGame
void loadGame(PermanentPlayerUpgrades &upgrades, Stats &stats) {
    FILE *fptr = fopen(SAVE_FILE, "r");
    if (fptr == nullptr) {
        printf("No save file found.");
        return;
    }
    fscanf(fptr, "%d%d%d%d%d%d%d%d%d", &upgrades.damagePerPipsLevel, &upgrades.explosionRadiusLevel, &upgrades.starterDicePerRunLevel, &upgrades.coins, &upgrades.coinMultiplierLevel,
        &stats.lifetime.diceThrown, &stats.lifetime.blocksBlownUp, &stats.lifetime.chestsOpened, &stats.bestRun);
    fclose(fptr);
}
