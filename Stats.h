/**
 * @brief Stats tracking
 * @author Dylan Walerius
 */
#pragma once

/**
 * @brief one set of counters
 */
struct StatCounts {
    int diceThrown = 0;
    int blocksBlownUp = 0;
    int chestsOpened = 0;
};

/**
 * @brief lifetime counters, counters for current run, and the best run so far
 */
struct Stats {
    // 2 different types of stats, lifetime and per run
    StatCounts lifetime;
    StatCounts run;
    int bestRun = 0; 

    /**
     * @brief restes the current run counters at the start of a run
     */
    void startRun() {
        run = StatCounts();
    }

    /**
     * @breif counts one die thrown for lifetime and for the run
     */
    void recordDie() {
        lifetime.diceThrown++;
        run.diceThrown++;
    }

    /**
     * @brief counts destroyed blocks, and updates the best run if this run is higher than the current best
     * @param amount blocks destroyed by one blast
     */
    void recordBlocks(int amount) {
        lifetime.blocksBlownUp += amount;
        run.blocksBlownUp += amount;
        if (run.blocksBlownUp > bestRun) {
            bestRun = run.blocksBlownUp;
        }
    }

    /**
     * @brief counts one chest opened for lifetime and for the run
     */
    void recordChest() {
        lifetime.chestsOpened++;
        run.chestsOpened++;
    }
};