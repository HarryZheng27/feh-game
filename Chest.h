/**
 * @brief Chest class declaration (buried chests that give upgrades when dug up)
 * @author Dylan Walerius (everythin in the file)
 */

#pragma once
#include "FEHImages.h"
#include "Ground.h"

// dimensions of the sprite
static const int CHEST_WIDTH = 28;
static const int CHEST_HEIGHT = 20;
static const int CHEST_OFFSET_X = 2;
static const int CHEST_OFFSET_Y = 12;
static const int CHEST_FRAMES = 10;
static const int CHEST_TICKS_PER_FRAME = 6;

/**
 * @brief a buried chest that opens, with an animation, once the ground covering it is gone
 */
class Chest {
    public:
        /**
        * @brief creates a closed chest
        * @param left x pixel of the chest hitbox, left edge
        * @param top y pixel of the chest hitbox, top edge
        */
        Chest(int left, int top); 

        /**
         * @brief draws the chest, or the current frame of its opening animation
         * @param frames array of CHEST_FRAMES animation images
        */
        void draw(FEHImage *frames);

        /**
         * @brief checks the ground over the chest and starts opening it if 90% or more of that ground is gone
         * @param ground the ground to check
         * @return true only on the moment 90% of the ground is gone, otherwise false
         */
        bool tryOpen(Ground &ground);

        /** 
         * @brief advances the opening animation by one tick
         */
        void tick();

        /**
         * @brief says whether the opening animation is currently playing
         * @return true while the chest is opening, otherwise false
         */
        bool isOpening();

        /**
         * @brief moves the chest up so it scrolls up with the ground
         * @param distance the number of pixels to move up
         */
        void moveUp(int distance);

    private:
        int left; // the leftmost position of the chest
        int top; // the topmost position of the chest
        bool opened = false;
        int openTicks = 0; // used for animation
};