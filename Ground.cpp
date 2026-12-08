#include "Ground.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "FEHLCD.h"
#include "FEHRandom.h"
#include "globals.h"

/**
 * @param low low bound
 * @param high high bound
 * @return random float between low and high
 */
static float randomBetween(const float low, const float high) {
    return low + (high - low) * (Random.RandInt() % 1000) / 1000.0f;
}

static Vector2d cellCenter(const int col, const int row) {
    return {GRID_LEFT + col * CELL_SIZE + CELL_SIZE / 2.0f, row * CELL_SIZE + CELL_SIZE / 2.0f};
}

/**
 * removes colliders from gameplay, DON'T TOUCH if you touch it might just implode
 */
static void removeColliders(const std::vector<RectangleCollider *> &targets) {
    if (targets.empty()) {
        return;
    }
    auto &all = gameplay.colliders;
    all.erase(std::remove_if(all.begin(), all.end(), [&](const std::unique_ptr<RectangleCollider> &collider) {
        return std::find(targets.begin(), targets.end(), collider.get()) != targets.end();
    }), all.end());
}

static RectangleCollider *addDebrisCollider(const Vector2d pos, PhysicsObject *physics) {
    gameplay.colliders.push_back(std::make_unique<RectangleCollider>(
        Vector2d(CELL_SIZE / 2.0f, CELL_SIZE / 2.0f), pos, physics, BOUNCINESS, FRICTION, 0));
    return gameplay.colliders.back().get();
}

Debris::Debris(const Vector2d pos, const Vector2d velocity, const int health, const unsigned int color)
    : health(health), physics(pos.x, pos.y, 1, true), collider(addDebrisCollider(pos, &physics)), renderer(*collider, color) {
    physics.setVelocity(velocity);
}

Debris::~Debris() {
    removeColliders({collider});
}

Ground::Ground() : health(COLS * ROWS, 0) {
    for (int row = GROUND_TOP / CELL_SIZE; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            cell(col, row) = BASE_HEALTH;
        }
    }
}

void Ground::reset() {
    removeColliders(colliders);
    colliders.clear();
    debris.clear();

    depth = 0; // new run starts back at the surface
    std::fill(health.begin(), health.end(), 0);
    for (int row = GROUND_TOP / CELL_SIZE; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            cell(col, row) = BASE_HEALTH;
        }
    }
    textureGenerated = false; // fresh texture next run
    dirty = true;
}

int &Ground::cell(const int col, const int row) {
    return health[row * COLS + col];
}

int Ground::cell(const int col, const int row) const {
    return health[row * COLS + col];
}

bool Ground::isSolid(const int x, const int y) const {
    const int col = static_cast<int>(std::floor((x - GRID_LEFT) / static_cast<float>(CELL_SIZE)));
    const int row = static_cast<int>(std::floor(y / static_cast<float>(CELL_SIZE)));
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS) {
        return false;
    }
    return cell(col, row) > 0;
}

std::vector<Ground::CellRect> Ground::mergeCells() const {
    std::vector<CellRect> rects;
    std::vector<bool> used(health.size(), false);

    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (!(!used[row * COLS + col] && cell(col, row) > 0)) {
                continue;
            }

            // make box as wide as possible
            int width = 1;
            while (col + width < COLS && (!used[row * COLS + col+width] && cell(col+width, row) > 0)) {
                ++width;
            }
            // then grow down while the whole row below matches
            int height = 1;
            while (row + height < ROWS) {
                bool fullRow = true;
                for (int i = 0; i < width && fullRow; ++i) {
                    fullRow = (!used[(row+height) * COLS + col+i] && cell(col+i, row+height) > 0);
                }
                if (!fullRow) {
                    break;
                }
                ++height;
            }

            for (int y = row; y < row + height; ++y) {
                for (int x = col; x < col + width; ++x) {
                    used[y * COLS + x] = true;
                }
            }
            rects.push_back({col, row, width, height});
        }
    }
    return rects;
}

void Ground::rebuild() {
    removeColliders(colliders);
    colliders.clear();

    for (const CellRect &rect : mergeCells()) {
        const Vector2d halfSize(rect.width * CELL_SIZE / 2.0f, rect.height * CELL_SIZE / 2.0f);
        const Vector2d center(GRID_LEFT + rect.col * CELL_SIZE + halfSize.x, rect.row * CELL_SIZE + halfSize.y);
        gameplay.colliders.push_back(std::make_unique<RectangleCollider>(halfSize, center, nullptr, BOUNCINESS, FRICTION, 0));
        colliders.push_back(gameplay.colliders.back().get());
    }

    dirty = false;
}

bool Ground::update() {
    bool result = false;
    if (!textureGenerated) {
        generateRandom();
        textureGenerated = true;
    }
    tickDebris();
    // one row per tick, so clearing several rows makes the ground rise smoothly instead of jumping
    if (layerCleared()) {
        shiftUp();
        result = true;
    }
    if (dirty) {
        rebuild();
    }
    return result;
}

void Ground::tickDebris() {
    for (auto item = debris.begin(); item != debris.end();) {
        Debris &piece = **item;
        piece.physics.tick();

        bool remove = false;
        if (piece.physics.getPos().y > LCD_HEIGHT + CELL_SIZE * 4) {
            remove = true; // fell out through a hole in the bottom
        } else {
            const bool slow = piece.physics.getVelocity().getMagnitude() < DEBRIS_REST_SPEED;
            piece.restTicks = slow ? piece.restTicks + 1 : 0;
            if (piece.restTicks >= REST_TICKS_TO_SETTLE) {
                if (piece.health > 0) {
                    settle(piece);
                }
                remove = true;
            }
        }
        item = remove ? debris.erase(item) : item + 1;
    }
}

void Ground::settle(const Debris &piece) {
    const Vector2d pos = piece.physics.getPos();
    const int col = static_cast<int>(std::floor((pos.x - GRID_LEFT) / CELL_SIZE));
    int row = std::min(ROWS - 1, static_cast<int>(std::floor(pos.y / CELL_SIZE)));
    if (col < 0 || col >= COLS) {
        return;
    }
    while (row >= 0 && cell(col, row) > 0) {
        --row;
    }
    if (row < 0) {
        return;
    }
    cell(col, row) = piece.health;
    dirty = true;
}

void Ground::draw() const {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            const int cellHealth = cell(col, row);
            if (cellHealth <= 0) {
                continue;
            }
            for (int y = row * CELL_SIZE; y < (row + 1) * CELL_SIZE; ++y) {
                for (int x = col * CELL_SIZE; x < (col + 1) * CELL_SIZE; ++x) {
                    // move with the screen shake
                    const int screenX = GRID_LEFT + x + shakeOffsetX;
                    const int screenY = y + shakeOffsetY;
                    // skip pixels shaken off screen, DrawPixel would wrap them around to the other side
                    if (screenX < 0 || screenX >= LCD_WIDTH || screenY < 0 || screenY >= LCD_HEIGHT) {
                        continue;
                    }
                    LCD.SetFontColor(pixelColor(x, y, cellHealth));
                    LCD.DrawPixel(screenX, screenY);
                }
            }
        }
    }
    for (const auto &piece : debris) {
        piece->renderer.tick();
    }
}

void Ground::launchDebris(const Vector2d position, const Vector2d offset, const float strength, const float radius,
                          const int health, const unsigned int color) {
    // random up speed
    const float upSpeed = (3 + 12 * strength) * randomBetween(0.8f, 1.2f);
    // side speed is offset + random value
    const float lean = offset.x / radius * DEBRIS_SIDE_BIAS + randomBetween(-1, 1);
    // clamp side speed so we don't just hit the side wall
    const float sideSpeed = std::max(-DEBRIS_MAX_SIDE_SPEED, std::min(DEBRIS_MAX_SIDE_SPEED, lean * DEBRIS_SIDE_SPEED));
    const Vector2d velocity(sideSpeed, -upSpeed);
    debris.push_back(std::make_unique<Debris>(position, velocity, health, color));
    debris.back()->physics.setAngularVelocity(randomBetween(-0.3f, 0.3f));
}

int Ground::damage(const Vector2d center, const float radius, const int amount) {
    return (damage(center, radius, radius, amount));
}

int Ground::damage(const Vector2d center, const float radiusX, const float radiusY, const int amount) {
    int voxelsDestroyed = 0;
    const float radius = std::max(radiusX, radiusY); // debris uses bigger radius
    // only visit cells inside the blast's bounding box
    const int firstCol = std::max(0, static_cast<int>(std::floor((center.x - radius - GRID_LEFT) / CELL_SIZE)));
    const int lastCol = std::min(COLS - 1, static_cast<int>(std::floor((center.x + radius - GRID_LEFT) / CELL_SIZE)));
    const int firstRow = std::max(0, static_cast<int>(std::floor((center.y - radius) / CELL_SIZE)));
    const int lastRow = std::min(ROWS - 1, static_cast<int>(std::floor((center.y + radius) / CELL_SIZE)));

    for (int row = firstRow; row <= lastRow; ++row) {
        for (int col = firstCol; col <= lastCol; ++col) {
            int &cellHealth = cell(col, row);
            if (cellHealth <= 0) {
                continue;
            }
            const Vector2d position = cellCenter(col, row);
            const Vector2d offset = position.subtract(center);
            
            const float scaledX = offset.x / radiusX;
            const float scaledY = offset.y / radiusY;
            const float distance = std::sqrt(scaledX * scaledX + scaledY * scaledY);
            if (distance >= 1) {
                continue;
            }

            const float strength = 1 - distance;
            
            cellHealth -= static_cast<int>(amount * strength);

            dirty = true;

            // debris is one solid color, so it takes the color from the middle of its cell
            const int middleX = col * CELL_SIZE + CELL_SIZE / 2;
            const int middleY = row * CELL_SIZE + CELL_SIZE / 2;

            if (cellHealth <= 0) {
                voxelsDestroyed++;
                if (debris.size() < MAX_DEBRIS && randomBetween(0, 1) < DESTROYED_DEBRIS_CHANCE) {
                    // some fully destroyed cells get thrown, 0 health so that they disappear upon landing
                    launchDebris(position, offset, strength, radius, 0,
                                 pixelColor(middleX, middleY, healthAtDepth(rowDepth(row)) / 3));
                }
            }
        }
    }

    if (dirty) {
        rebuild();
    }
    return voxelsDestroyed;
}



// texture gen

/**
 * @return bilinear interpolation
 */
static float lerp(const float a, const float b, const float t) {
    return a + (b - a) * t;
}


float Ground::noisePoint(const int x, const int y, const int octave) const {
    const int tableX = (x + octave * 17) % NOISE_TABLE_SIZE;
    const int tableY = (y + octave * 29) % NOISE_TABLE_SIZE;
    return noiseTable[tableY][tableX];
}

float Ground::valueNoise(const float x, const float y, const int octave) const {
    const int left = static_cast<int>(std::floor(x));
    const int top = static_cast<int>(std::floor(y));
    float tx = x - left;
    float ty = y - top;
    tx = tx * tx * (3 - 2 * tx);
    ty = ty * ty * (3 - 2 * ty);

    const float topBlend = lerp(noisePoint(left, top, octave), noisePoint(left + 1, top, octave), tx);
    const float bottomBlend = lerp(noisePoint(left, top + 1, octave), noisePoint(left + 1, top + 1, octave), tx);
    return lerp(topBlend, bottomBlend, ty);
}

unsigned int Ground::stoneColor(const int x, const int worldY) const {
    // stack a few layers of noise, big blobs first then smaller and weaker ones on top for detail
    float total = 0;
    float maxTotal = 0;
    float strength = 1;
    float scale = NOISE_SCALE;
    for (int octave = 0; octave < NOISE_OCTAVES; octave++) {
        total += valueNoise(x / scale, worldY / scale, octave) * strength;
        maxTotal += strength;
        strength /= 2;
        scale /= 2;
    }
    float value = total / maxTotal; // back to 0-1

    value = (value - 0.5f) * NOISE_CONTRAST + 0.5f;

    // snap to a palette color
    const int index = std::max(0, std::min(STONE_PALETTE_SIZE - 1, static_cast<int>(value * STONE_PALETTE_SIZE)));
    return STONE_PALETTE[index];
}

void Ground::generateRandom() {
    for (int y = 0; y < NOISE_TABLE_SIZE; y++) {
        for (int x = 0; x < NOISE_TABLE_SIZE; x++) {
            noiseTable[y][x] = Random.RandInt() / 32766.0f;
        }
    }
    textureRowsShifted = 0;
    for (int y = 0; y < TEXTURE_HEIGHT; y++) {
        for (int x = 0; x < TEXTURE_WIDTH; x++) {
            textureArray[y][x] = stoneColor(x, y);
        }
    }
}

void Ground::updateRandom(int rows) {

    textureRowsShifted += rows;
    // every row moves up,then the rows left open at the bottom get new noise
    for (int y = 0; y < TEXTURE_HEIGHT - rows; y++) {
        for (int x = 0; x < TEXTURE_WIDTH; x++) {
            textureArray[y][x] = textureArray[y + rows][x];
        }
    }

    for (int y = TEXTURE_HEIGHT - rows; y < TEXTURE_HEIGHT; ++y) {
        for (int x = 0; x < TEXTURE_WIDTH; x++) {
            textureArray[y][x] = stoneColor(x, y + textureRowsShifted);
        }
    }
}

int Ground::healthAtDepth(const int rowDepth) {
    return BASE_HEALTH + std::max(0, rowDepth) / ROWS_PER_HEALTH;
}

float Ground::brightnessAtDepth(const int rowDepth) {
    return std::max(MIN_DEPTH_BRIGHTNESS, 1 / (1 + std::max(0, rowDepth) / ROWS_PER_DARKEN));
}

int Ground::rowDepth(const int row) const {
    return depth - (ROWS - 1 - row);
}

unsigned int Ground::pixelColor(const int x, const int y, const int cellHealth) const {
    const unsigned int color = textureArray[y / TEXTURE_PIXEL_SIZE][x / TEXTURE_PIXEL_SIZE];

    const int spawnDepth = rowDepth(y / CELL_SIZE);
    const float healthFraction = std::min(1.0f, static_cast<float>(cellHealth) / healthAtDepth(spawnDepth));
    const float brightness = (DAMAGED_BRIGHTNESS + (1 - DAMAGED_BRIGHTNESS) * healthFraction) * brightnessAtDepth(spawnDepth);
    // binary shift
    auto channel = [&](const int shift) {
        return static_cast<unsigned int>(((color >> shift) & 0xFF) * brightness) << shift;
    };
    return channel(16) | channel(8) | channel(0);
}

bool Ground::layerCleared() const {
    // checks every row from the surface down, so we don't get ridges that never get pushed up
    for (int row = GROUND_TOP / CELL_SIZE; row < ROWS; ++row) {
        int solidCells = 0;
        for (int col = 0; col < COLS; ++col) {
            if (cell(col, row) > 0) {
                ++solidCells;
            }
        }
        if (solidCells <= COLS * SURFACE_CLEAR_FRACTION) {
            return true;
        }
    }
    return false;
}

void Ground::shiftUp() {
    ++depth;

    // the top row falls off the top of the grid, a fresh full-health row comes in at the bottom
    std::move(health.begin() + COLS, health.end(), health.begin());
    std::fill(health.end() - COLS, health.end(), healthAtDepth(depth));
    updateRandom(CELL_SIZE / TEXTURE_PIXEL_SIZE);

    // debris rides along so resting pieces stay on the ground
    for (const auto &piece : debris) {
        piece->physics.translate(Vector2d(0, -CELL_SIZE));
    }
    dirty = true;
}
