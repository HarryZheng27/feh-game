/**
 * @author Harry Zheng
 */
#pragma once
#include <memory>
#include <vector>

#include "BoxRenderer.h"
#include "PhysicsObject.h"
#include "RectangleCollider.h"
#include "Vector2d.h"

/**
 * Reference:
 * https://lodev.org/cgtutor/randomnoise.html
 */


static constexpr int CELL_SIZE = 2;
static constexpr int GRID_LEFT = LCD_WIDTH / 5 + 10;
static constexpr int GRID_RIGHT = LCD_WIDTH * 4 / 5 - 10;
static constexpr int COLS = (GRID_RIGHT - GRID_LEFT) / CELL_SIZE;
static constexpr int ROWS = LCD_HEIGHT / CELL_SIZE;
static constexpr int GROUND_TOP = LCD_HEIGHT / 2;
static constexpr int GROUND_WIDTH = GRID_RIGHT-GRID_LEFT;
static constexpr int GROUND_HEIGHT = LCD_HEIGHT - GROUND_TOP;

// ground gets tougher and darker the deeper the player digs, depth is counted in rows shifted up
static constexpr int BASE_HEALTH = 30; // health of the starting ground
static constexpr int ROWS_PER_HEALTH = 20; // +1 health for every this many rows dug
static constexpr float ROWS_PER_DARKEN = 2000.0f; // the stone is half as bright after this many rows
static constexpr float MIN_DEPTH_BRIGHTNESS = 0.4f; // the stone never gets darker than this from depth alone
static constexpr int MAX_DEPTH = 3000; // the run ends automatically once this many rows have been dug
static constexpr int MAX_DEBRIS = 80; // so we don't have too many physics calculations
static constexpr float DESTROYED_DEBRIS_CHANCE = 0.3f; //chance for a destroyed voxel to become derbis
static constexpr int REST_TICKS_TO_SETTLE = 30; // after a while derbis settles back into the grid
static constexpr float DEBRIS_REST_SPEED = GRAVITY_CONSTANT * 6;
// debris sideways launch, in pixels per tick
static constexpr float DEBRIS_SIDE_SPEED = 4.0f;// raise to throw debris wider
static constexpr float DEBRIS_MAX_SIDE_SPEED = 6.0f;
static constexpr float DEBRIS_SIDE_BIAS = 1.5f;//how much offset affects debris vs the random sideways force
static constexpr float BOUNCINESS = 0.5f;
static constexpr  float FRICTION = 0.6f;

// once the surface row (the one at GROUND_TOP) or any row below it has this fraction of its cells or less left,
// everything shifts up a row and a fresh row is generated at the bottom
static constexpr float SURFACE_CLEAR_FRACTION = 0.15f;

// texture, one value per TEXTURE_PIXEL_SIZE x TEXTURE_PIXEL_SIZE block of screen pixels in the grid
static constexpr int TEXTURE_PIXEL_SIZE = 2;
static constexpr int TEXTURE_WIDTH = COLS * CELL_SIZE / TEXTURE_PIXEL_SIZE;
static constexpr int TEXTURE_HEIGHT = ROWS * CELL_SIZE / TEXTURE_PIXEL_SIZE;
// texture noise, makes smooth blobs of color instead of static
static constexpr float NOISE_SCALE = 12.0f;// width of the biggest blobs, in texture pixels
static constexpr int NOISE_OCTAVES = 3;// layers of noise, each one has blobs half the size and half the strength
static constexpr float NOISE_CONTRAST = 2.0f;// stretches the noise out so every palette color shows up, raise for more contrast
static constexpr int NOISE_TABLE_SIZE = 64;// random values per side of the noise table, the pattern repeats after this many grid points
// stone colors from darkest to lightest, the noise gets snapped to one of these
static constexpr unsigned int STONE_PALETTE[] = {0x34363C, 0x44474F, 0x555962, 0x666B75, 0x787E89};
static constexpr int STONE_PALETTE_SIZE = sizeof(STONE_PALETTE) / sizeof(STONE_PALETTE[0]);
static constexpr float DAMAGED_BRIGHTNESS = 0.45f; // how bright a nearly dead cell is, full health is 1

/**
 * @author Harry Zheng
 */
struct Debris {
    /**
     * spawns a debris with the following parameters
     * @param pos location vector
     * @param velocity velocity vector
     * @param health starting health (should always be zero now)
     * @param color color
     */
    Debris(Vector2d pos, Vector2d velocity, int health, unsigned int color);

    /**
     * destructor, removes this debris's collider from gameplay
     */
    ~Debris();

    /**
     * copy constructor, in this case, we just want to delete it since no copies can exist
     * for this struct this is strictly necessary as repeated pointers to the same object could result
     * in a segmentation fault due to the collider/physicsobject pointer no longer existing upon the deletion of
     * one of the copied objects
     *
     * don't ask how I found this out this was hell to debug
     */
    Debris(const Debris &) = delete;
    Debris &operator=(const Debris &) = delete;

    int health;
    int restTicks = 0;
    PhysicsObject physics;
    RectangleCollider *collider;
    BoxRenderer renderer;
};


/**
 * @author Harry Zheng
 */
class Ground {
public:
    /**
     * constructor, fills everything below GROUND_TOP with full-health cells,
     * the texture isn't generated until the first update
     */
    Ground();

    /**
     * copy constructor, in this case, we just want to delete it since no copies can exist
     * for this struct this is strictly necessary as repeated pointers to the same object could result
     * in a segmentation fault due to the collider/physicsobject pointer no longer existing upon the deletion of
     * one of the copied objects
     *
     * don't ask how I found this out this was hell to debug
     */
    Ground(const Ground &) = delete;
    Ground &operator=(const Ground &) = delete;

    /**
     * removes this ground's colliders and debris from gameplay and remakes ground
     */
    void reset();

    /**
     * damages every cell in a circle, cells closer to the center take more damage, some destroyed cells get thrown as debris
     * @param center center of the blast, in screen pixels
     * @param radius blast radius, in pixels
     * @param amount damage at the center, falls off to 0 at the edge
     * @return number of cells destroyed
     */
    int damage(Vector2d center, float radius, int amount);

    /**
     * same as the circular damage, but stretched into an ellipse, debris is thrown using the bigger radius
     * @param center center of the blast, in screen pixels
     * @param radiusX horizontal blast radius, in pixels
     * @param radiusY vertical blast radius, in pixels
     * @param amount damage at the center, falls off to 0 at the edge
     * @return number of cells destroyed
     */
    int damage(Vector2d center, float radiusX, float radiusY, int amount);

    /**
     * @param x screen x
     * @param y screen y
     * @return whether the cell at that pixel has health left, false if it's outside the grid
     */
    bool isSolid(int x, int y) const;

    /**
     * call once per tick, generates the texture on the first call, moves the debris,
     * shifts up a row if a layer is cleared and rebuilds the colliders if anything changed
     * @return whether the ground shifted up a row this tick
     */
    bool update();

    /**
     * draws every solid cell, darkened by damage and depth, then the debris
     */
    void draw() const;

private:
    /**
     * fills the noise table with new random values and generates the whole texture from it
     */
    void generateRandom();

    /**
     * moves the entire texture array up by rows and regenerates the bottom
     * @param rows how many texture rows (not screen pixels) to move up by
     */
    void updateRandom(int rows);

    /**
     * @param x texture x
     * @param worldY dynamic texture Y, shifts up as ground shifts up
     * @return the stone color at that spot
     */
    unsigned int stoneColor(int x, int worldY) const;


    /**
     * @return random smooth noise value at a point
     */
    float noisePoint(int x, int y, int octave) const;


    /**
     * smooth noise generator
     * @param octave which noise layer, each layer reads a different part of the noise table
     * @return float between 0 and 1
     */
    float valueNoise(float x, float y, int octave) const;

    /**
     * @return the texture color at a grid pixel, darkened by how damaged that cell is and how deep its row is
     */
    unsigned int pixelColor(int x, int y, int cellHealth) const;

    /**
     * @param rowDepth depth a row was spawned at
     * @return starting health of a cell spawned at that depth
     */
    static int healthAtDepth(int rowDepth);

    /**
     * @param rowDepth depth a row was spawned at
     * @return 0-1 brightness multiplier for stone spawned at that depth
     */
    static float brightnessAtDepth(int rowDepth);

    /**
     * @param row grid row
     * @return the depth that row was spawned at, negative for rows that were part of the starting ground
     */
    int rowDepth(int row) const;

    int depth = 0; // how many rows the ground has shifted up this run

    /**
     * @return whether the surface row or any row below it is cleared enough to shift everything up
     */
    bool layerCleared() const;

    /**
     * moves the ground, its texture and debris up a row and generates a new row at the bottom
     */
    void shiftUp();

    unsigned int textureArray[TEXTURE_HEIGHT][TEXTURE_WIDTH] = {};
    // generated on the first update instead of in the constructor, which runs before main gets to seed the generator
    bool textureGenerated = false;

    float noiseTable[NOISE_TABLE_SIZE][NOISE_TABLE_SIZE] = {};

    int textureRowsShifted = 0;

        /**
         * @author Harry Zheng
         */
        struct CellRect {
            int col, row, width, height;
        };

        std::vector<int> health;
        std::vector<RectangleCollider *> colliders;
        std::vector<std::unique_ptr<Debris>> debris;
        bool dirty = true;

        /**
         * @param col grid column
         * @param row grid row
         * @return the pointer to the health of that cell, can be changed through reference
         */
        int &cell(int col, int row);

        /**
         * @param col grid column
         * @param row grid row
         * @return the health of that cell
         */
        int cell(int col, int row) const;

        /**
         * removes the old ground colliders and makes new ones, merging solid cells into as few rectangles as possible
         * using a greedy left to right and then top down strategy
         */
        void rebuild();

        /**
         * moves every piece of debris, removes pieces that fell off screen,
         * and settles or removes pieces that have been resting long enough
         */
        void tickDebris();

        /**
         * puts a resting piece of debris back into the grid, in the first empty cell at or above where it landed
         * @param piece the debris to settle, its health becomes the cell's health
         */
        void settle(const Debris &piece);

        /**
         * throws a piece of debris up and away from the blast
         * @param position where the debris starts
         * @param offset position minus the blast center
         * @param strength 0-1, how close it was to the center of the blast, closer goes higher
         * @param radius blast radius
         * @param health health the debris settles back into the ground with, 0 means it disappears when it lands
         * @param color debris color
         */
        void launchDebris(Vector2d position, Vector2d offset, float strength, float radius, int health, unsigned int color);

    /**
     * @return rectangles that are as large as possible from solid cells in the ground grid
     */
    std::vector<CellRect> mergeCells() const;
};
