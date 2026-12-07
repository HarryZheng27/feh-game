#pragma once
#include <memory>
#include <vector>

#include "BoxRenderer.h"
#include "PhysicsObject.h"
#include "RectangleCollider.h"
#include "Vector2d.h"

static constexpr int CELL_SIZE = 2;
static constexpr int GRID_LEFT = LCD_WIDTH / 5 + 10;
static constexpr int GRID_RIGHT = LCD_WIDTH * 4 / 5 - 10;
static constexpr int COLS = (GRID_RIGHT - GRID_LEFT) / CELL_SIZE;
static constexpr int ROWS = LCD_HEIGHT / CELL_SIZE;
static constexpr int GROUND_TOP = LCD_HEIGHT / 2;
static constexpr int GROUND_WIDTH = GRID_RIGHT-GRID_LEFT;
static constexpr int GROUND_HEIGHT = LCD_HEIGHT - GROUND_TOP;

static constexpr int START_HEALTH = 50;
static constexpr int LOOSE_HEALTH = 16;   // health threshold for a piece of ground to become debris
static constexpr int MAX_DEBRIS = 80;     // so we don't have too many physics calculations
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
static constexpr float SURFACE_CLEAR_FRACTION = 0.1f;

// texture, one value per TEXTURE_PIXEL_SIZE x TEXTURE_PIXEL_SIZE block of screen pixels in the grid
static constexpr int TEXTURE_PIXEL_SIZE = 2;
static_assert(CELL_SIZE % TEXTURE_PIXEL_SIZE == 0, "shifting the ground up a cell must move a whole number of texture rows");
static constexpr int TEXTURE_WIDTH = COLS * CELL_SIZE / TEXTURE_PIXEL_SIZE;
static constexpr int TEXTURE_HEIGHT = ROWS * CELL_SIZE / TEXTURE_PIXEL_SIZE;
static constexpr int TEXTURE_MIN_GRAY = 50;  // 0-255, darkest a texture pixel can be
static constexpr int TEXTURE_MAX_GRAY = 125; // 0-255, lightest a texture pixel can be
static constexpr float DAMAGED_BRIGHTNESS = 0.45f; // how bright a nearly dead cell is, full health is 1

struct Debris {
    Debris(Vector2d pos, Vector2d velocity, int health, unsigned int color);
    ~Debris(); // destructor
    /**
     * ensure uncopyable
     */
    Debris(const Debris &) = delete;
    Debris &operator=(const Debris &) = delete;

    int health;
    int restTicks = 0;
    PhysicsObject physics;
    RectangleCollider *collider;
    BoxRenderer renderer;
};


class Ground {
public:
    Ground();

    /**
     * ensure uncopyable
     */
    Ground(const Ground &) = delete;
    Ground &operator=(const Ground &) = delete;

    /**
     * removes this ground's colliders and debris from gameplay and restores a fresh, full-health ground
     */
    void reset();

    int damage(Vector2d center, float radius, int amount);

    bool isSolid(int x, int y) const;

    bool update();
    void draw() const;

private:
    void generateRandom();



    /**
     * moves the entire texture array up by rows and regenerates the bottom
     * @param rows how many texture rows (not screen pixels) to move up by
     */
    void updateRandom(int rows);

    static unsigned int convertIntToGrayscaleColor(int value);

    /**
     * @return the texture color at a grid pixel, darkened by how damaged that cell is
     */
    unsigned int pixelColor(int x, int y, int cellHealth) const;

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

        struct CellRect {
            int col, row, width, height, key;
        };

        std::vector<int> health;
        std::vector<RectangleCollider *> colliders;
        std::vector<std::unique_ptr<Debris>> debris;
        bool dirty = true;

        int &cell(int col, int row);
        int cell(int col, int row) const;
        void rebuild();
        void tickDebris();

        void settle(const Debris &piece);

        std::vector<CellRect> mergeCells(int (*keyOf)(int)) const;
};
