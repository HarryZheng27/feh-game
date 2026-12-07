#pragma once
#include "PhysicsObject.h"
#include "RectangleCollider.h"
#include "BoxRenderer.h"
#include "Vector2d.h"
#include "DiceFace.h"
#include "PlayerUpgrades.h"

class Dice {
    public:
        // constructor with just position for now, can later pass in a dicestats struct
        Dice(float x, float y, const PlayerUpgrades &upgrades);
        // removes collider from the global list
        ~Dice();
        // draws the dice
        void tick();
        // sets velocity
        void launch(Vector2d);
        // rolls a random number from the faces of the dice
        int roll();
        // boolean that says whether the die is at rest
        bool atRest();
        void explode(int size);
        Vector2d getPos();
        bool isExploded();
        void lightFuse(int ticks);
        bool fuseFinished();
        int getLastRoll();
    private:
        // puts a face's dots on the renderer
        void showFace(int index);
        PhysicsObject physics;
        RectangleCollider *collider;
        BoxRenderer renderer;
        // array of each face, gets initialized to 1-6
        DiceFace faces[6];
        // each dice gets its own rest ticks to determine once it is at rest
        int restTicks = 0;
        // this is so that it doesn't get set to done when spawned it, it waits until after it is launched
        bool rolling = false;
        bool exploded;
        int fuseTicks = -1;
        // how long, in ticks, has it been since fuse was lit
        int fuseLength = 0;

        int ticksSinceBlink = 0;

        bool blinkOn = false;
        int lastRoll;
        // index into faces of the face being drawn
        int shownFace = 0;
        // ticks since the drawn face last changed, for flickering while rolling
        int faceTicks = 0;
};