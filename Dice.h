/**
 * @brief Dice class declaration
 * @author Dylan Walerius and Henry Zheng
 */

#pragma once
#include "PhysicsObject.h"
#include "RectangleCollider.h"
#include "BoxRenderer.h"
#include "Vector2d.h"
#include "DiceFace.h"
#include "PlayerUpgrades.h"

/**
 * @brief one exploding die: a physics body with a collider, six faces, a roll, and a fuse timer
 */
class Dice {
    public:
        /**
         * @brief creates a die and adds its collider to the gameplay colliders
         * @param x starting x position
         * @param y starting y position
         * @param upgrades the run upgrades, needed for the face values of the die
         * @author Dylan Walerius
         */
        Dice(float x, float y, const PlayerUpgrades &upgrades);

        /**
         * @brief removes the die's colider from the global list
         * @author Dylan Walerius
         */
        ~Dice();

        /**
         * @brief moves and draws the die, flickers the faces while rolling, blinks the fuse, 
         * and counts how long the die has been at rest
         * @author Dylan Walerius and Harry Zheng
         */
        void tick();

        /**
         * @brief sets the die's velocity and starts it rolling
         * @param velocity the starting velocity
         * @author Dylan Walerius
         */
        void launch(Vector2d);

        /**
         * @brief picks one of the six faces at random and shows it
         * @return the number of pips on the face
         * @author Dylan Walerius
         */
        int roll();
        
        /**
         * @brief says whether the die has been slow enough for long enough to count as landed
         * @return true the first time the die is at rest
         * @author Dylan Walerius
         */
        bool atRest();

        /**
         * @brief marks the die as exploded
         * @param size unused, kept from an earlier design
         * @author Dylan Walerius
         */
        void explode(int size);

        /**
         * @brief gets the die's position
         * @return the center of the die
         * @author Dylan Walerius
         */
        Vector2d getPos();

        /**
         * @brief returns whether the die has exploded or not
         * @return true if expldoe was called
         * @author Dylan Walerius
         */
        bool isExploded();

        /**
         * @brief starts the fuse, the die blinks faster as it burns down
         * @param ticks how many ticks until the explosion
         * @author Dylan Walerius and Harry Zheng
         */
        void lightFuse(int ticks);

        /**
         * @brief counts the fuse down by one tick each call
         * @return true on the tick the fuse runs out
         * @author Dylan Walerius
         */
        bool fuseFinished();

        /**
         * @brief gets the most recent roll
         * @return pips on the last face roll, or -1 if the die has not rolled
         * @author Dylan Walerius
         */
        int getLastRoll();

    private:
        /**
         * @brief puts the dots of one face on the renderer
         * @param index which of the six faces to show
         * @author Dylan Walerius and Harry Zheng
         */
        void showFace(int index);
        PhysicsObject physics; // the physics object for the die
        RectangleCollider *collider; // the collider for the die
        BoxRenderer renderer; // the renderer for the die
        DiceFace faces[6]; // array of each face, gets initialized to 1-6
        int restTicks = 0; // each dice gets its own rest ticks to determine once it is at rest
        bool rolling = false; // this is so that it doesn't get set to done when spawned it, it waits until after it is launched
        bool exploded; // true if exploded, false otherwise
        int fuseTicks = -1; // how long, in ticks, has it been since fuse was lit
        int fuseLength = 0; // gets set to how long the fuse is
        int ticksSinceBlink = 0; // keeps track of ticks since last blink
        bool blinkOn = false; // gets set to true once the die starts blinking
        int lastRoll; // int of the last roll
        int shownFace = 0; // index into faces of the face being drawn
        int faceTicks = 0; // ticks since the drawn face last changed, for flickering while rolling
};