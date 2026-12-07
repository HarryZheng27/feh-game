#pragma once

struct StatCounts {
    int diceThrown = 0;
    int blocksBlownUp = 0;
    int chestsOpened = 0;
};

struct Stats {
    // 2 different types of stats, lifetime and per run
    StatCounts lifetime;
    StatCounts run;
    int bestRun = 0; 

    // creates new StatCounts on a new run
    void startRun() {
        run = StatCounts();
    }

    void recordDie() {
        lifetime.diceThrown++;
        run.diceThrown++;
    }

    void recordBlocks(int amount) {
        lifetime.blocksBlownUp += amount;
        run.blocksBlownUp += amount;
        if (run.blocksBlownUp > bestRun) {
            bestRun = run.blocksBlownUp;
        }
    }

    void recordChest() {
        lifetime.chestsOpened++;
        run.chestsOpened++;
    }
};