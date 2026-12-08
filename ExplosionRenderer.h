/**
 * @brief Explosion animation
 * @author Dylan Walerius
 */
#pragma once
#include "Vector2d.h"

/**
 * @brief plays the explostion sprite animation at a position
 */
class ExplosionRenderer {
    public:
    /**
     * @brief loads the explosion frames
     */
    ExplosionRenderer();

    /**
     * @brief draws the current animation frame
     */
    void tick();

    /**
     * @brief starts a new explosion animation centered at a position
     * @param size sprite size setting, not used
     * @param pos center of the explosion
     */
    void create(int size, Vector2d pos);

    Vector2d position; // top left corner where the sprite is drawn
    bool playing = false; // true while an explosion animation is playing
    int frameCount; // ticks of the current animatin frame
    int animationCount; // index of the animation frame being shown
    int sizeSet; // size passed to create, unused
};