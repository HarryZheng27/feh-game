/**
 * @author Harry Zheng
 */
#pragma once
#include <string>
#include <vector>

#include "Vector2d.h"

/**
 * when you see that random instagram reel about satisfying gameplay :p
 * partially translated from a previous project
 *
 * I would cite the reel I saw as reference but I can't find it anymore :<
*/

// hit stop
static constexpr int HIT_STOP_BASE_TICKS = 2;
static constexpr int HIT_STOP_TICKS_PER_PIP = 1;

// screen shake
static constexpr float SHAKE_PER_PIP = 0.8f; //pixels
static constexpr float SHAKE_MAX = 6.0f;
static constexpr int SHAKE_TICKS = 15; //how long to shake for

// flash and shockwave
static constexpr int FLASH_TICKS = 2; // how many frames the white flash shows for
static constexpr float FLASH_SIZE = 0.8f; // flash radius as a fraction of the blast radius
static constexpr int SHOCKWAVE_TICKS = 14; // how long the ring takes to grow to the blast radius

// sparks
static constexpr int SPARKS_BASE = 10;
static constexpr int SPARKS_PER_PIP = 5;
static constexpr float SPARK_MIN_SPEED = 1.5f; // pixels per tick
static constexpr float SPARK_MAX_SPEED = 5.0f;
static constexpr float SPARK_GRAVITY = 0.15f;
static constexpr float SPARK_DRAG = 0.93f; // velocity gets multiplied by this every tick so they slow down
static constexpr int SPARK_LIFE = 30;// max ticks a spark lives
static constexpr int SPARK_SIZE = 2;

// smoke
static constexpr int SMOKE_BASE = 3;
static constexpr int SMOKE_PER_PIP = 1;
static constexpr float SMOKE_RISE_SPEED = 0.5f; // pixels per tick
static constexpr int SMOKE_LIFE = 70;
static constexpr int SMOKE_START_SIZE = 3;
static constexpr int SMOKE_END_SIZE = 8;
static constexpr int SMOKE_GRAY = 0x80; //smoke color

// text popups
static constexpr float POPUP_RISE_SPEED = 0.5f; // pixels per tick
static constexpr int POPUP_LIFE = 70;
static constexpr int POPUP_LINE_SPACING = 18; // gap between popups that spawn at the same spot

/**
 * @author Harry Zheng
 */
struct Shockwave {
    Vector2d center;
    float radius; // the size it grows to
    int age;      // ticks since it was made
};

/**
 * @author Harry Zheng
 */
struct Particle {
    Vector2d pos;
    Vector2d velocity;
    int age;  // ticks since it was made
    int life; // ticks it lives for
    bool smoke; // smoke if true, spark if false
};

/**
 * @author Harry Zheng
 */
struct Popup {
    Vector2d pos;
    std::string text;
    unsigned int color;
    int age;  // ticks since it was made
    int life; // ticks it lives for
};

/**
 * @author Harry Zheng
 */
class Effects {
public:
    /**
     * starts every explosion effect, bigger power means bigger effects
     * @param center where the explosion is
     * @param radius blast radius, the flash and shockwave match it
     * @param power what number was rolled
     */
    void explode(Vector2d center, float radius, int power);

    /**
     * makes floating text that rises and fades
     * @param pos where the text is centered
     * @param text what it says
     * @param color text color
     * @param life how many ticks it stays on screen
     */
    void popup(Vector2d pos, const std::string &text, unsigned int color, int life = POPUP_LIFE);

    /**
     * @return whether the game world should be paused for hit stop
     */
    bool hitStopping() const;

    /**
     * moves everything along a tick and updates the screen shake, call once per tick after draw
     */
    void tick();

    /**
     * draws every effect, call after the game world is drawn so effects are on top
     */
    void draw() const;

    /**
     * removes every effect and stops the shake, for starting a new run
     */
    void clear();

private:
    /**
     * draws a spark, it goes white to yellow to orange to red as it ages
     * @param spark the spark to draw
     */
    void drawSpark(const Particle &spark) const;

    /**
     * draws a puff of smoke, it grows and fades as it ages
     * @param smoke the smoke to draw
     */
    void drawSmoke(const Particle &smoke) const;

    /**
     * draws popup text centered on its position and kept on screen, fades out over the second half of its life
     * @param popup the popup to draw
     */
    void drawPopup(const Popup &popup) const;

    int hitStopTicks = 0;

    float shakeStrength = 0; // how far the screen moves at the start of the shake, in pixels
    int shakeTicks = 0;      // ticks of shaking left

    int flashTicks = 0; // frames of flash left
    Vector2d flashCenter;
    float flashRadius = 0;

    std::vector<Shockwave> shockwaves;
    std::vector<Particle> particles;
    std::vector<Popup> popups;
};
