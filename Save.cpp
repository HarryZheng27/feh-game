#include "Save.h"
#include <fstream>

static const char *SAVE_FILE = "savegame.txt";

// writes to a file with upgrades and stats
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

// loads from that file in the same order written to, pass in upgrades and stats to write to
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
