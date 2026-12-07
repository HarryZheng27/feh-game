#include "Save.h"
#include <fstream>

static const char *SAVE_FILE = "savegame.txt";

void saveGame(PermanentPlayerUpgrades &upgrades, Stats &stats) {
    FILE *fptr = fopen(SAVE_FILE, "w");
    if (fptr == nullptr) {
        printf("Could not wirte to file.");
        return;
    }
    fprintf(fptr, "%d %d %d %d %d\n", upgrades.damagePerPipsLevel, upgrades.explosionRadiusLevel, upgrades.starterDicePerRunLevel, upgrades.coinMultiplierLevel, upgrades.coins);
    fprintf(fptr, "%d %d %d %d\n", stats.lifetime.diceThrown, stats.lifetime.blocksBlownUp, stats.lifetime.chestsOpened, stats.bestRun);
    fclose(fptr);
}

void loadGame(PermanentPlayerUpgrades &upgrades, Stats &stats) {
    FILE *fptr = fopen(SAVE_FILE, "r");
    if (fptr == nullptr) {
        printf("No save file found.");
        return;
    }
    fscanf(fptr, "%d%d%d%d%d%d%d%d%d", &upgrades.damagePerPipsLevel, &upgrades.explosionRadiusLevel, &upgrades.starterDicePerRunLevel, &upgrades.coinMultiplierLevel, &upgrades.coins, 
        &stats.lifetime.diceThrown, &stats.lifetime.blocksBlownUp, &stats.lifetime.chestsOpened, &stats.bestRun);
    fclose(fptr);
}
