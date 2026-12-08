#include "Effects.h"

#include <algorithm>
#include <cmath>

#include "FEHLCD.h"
#include "FEHRandom.h"
#include "PhysicsObject.h"
#include "globals.h"

static constexpr int CHAR_WIDTH = 12;
static constexpr int CHAR_HEIGHT = 17;

/**
 * @param low low bound
 * @param high high bound
 * @return random float between low and high
 */
static float randomBetween(const float low, const float high) {
    return low + (high - low) * (Random.RandInt() % 1000) / 1000.0f;
}

/**
 * @param color the color to darken
 * @param brightness 1 is the full color, 0 is black
 * @return the color darkened by brightness
 */
static unsigned int darken(const unsigned int color, const float brightness) {
    const unsigned int red = static_cast<unsigned int>(((color >> 16) & 0xFF) * brightness);
    const unsigned int green = static_cast<unsigned int>(((color >> 8) & 0xFF) * brightness);
    const unsigned int blue = static_cast<unsigned int>((color & 0xFF) * brightness);
    return red << 16 | green << 8 | blue; // direct addition
}

/**
 * draws a pixel in the current font color, skipping it if it's off screen
 */
static void drawPixelOnScreen(const int x, const int y) {
    if (x < 0 || x >= LCD_WIDTH || y < 0 || y >= LCD_HEIGHT) {
        return;
    }
    LCD.DrawPixel(x, y);
}

/**
 * fills a square centered on a point, the parts off screen are skipped
 */
static void fillSquare(const int centerX, const int centerY, const int size) {
    const int left = centerX - size / 2;
    const int top = centerY - size / 2;
    for (int y = top; y < top + size; y++) {
        for (int x = left; x < left + size; x++) {
            drawPixelOnScreen(x, y);
        }
    }
}

/**
 * fills a circle one row at a time, the parts off screen are skipped
 */
static void fillCircle(const int centerX, const int centerY, const int radius) {
    for (int dy = -radius; dy <= radius; dy++) {
        const int halfWidth = static_cast<int>(std::sqrt(static_cast<float>(radius * radius - dy * dy)));
        for (int dx = -halfWidth; dx <= halfWidth; dx++) {
            drawPixelOnScreen(centerX + dx, centerY + dy);
        }
    }
}

/**
 * draws the outline of a circle by stepping around it, the parts off screen are skipped
 */
static void drawRing(const int centerX, const int centerY, const float radius) {
    const int steps = std::max(8, static_cast<int>(2 * PI * radius * 1.5f));
    for (int i = 0; i < steps; i++) {
        const float angle = 2 * PI * i / steps;
        const int x = static_cast<int>(std::lround(centerX + std::cos(angle) * radius));
        const int y = static_cast<int>(std::lround(centerY + std::sin(angle) * radius));
        drawPixelOnScreen(x, y);
    }
}

void Effects::explode(const Vector2d center, const float radius, const int power) {
    hitStopTicks = HIT_STOP_BASE_TICKS + HIT_STOP_TICKS_PER_PIP * power;

    shakeStrength = std::min(SHAKE_MAX, SHAKE_PER_PIP * power);
    shakeTicks = SHAKE_TICKS;

    flashTicks = FLASH_TICKS;
    flashCenter = center;
    flashRadius = radius * FLASH_SIZE;

    shockwaves.push_back({center, radius, 0});

    // sparks fly out in every direction at random speeds
    const int sparkCount = SPARKS_BASE + SPARKS_PER_PIP * power;
    for (int i = 0; i < sparkCount; i++) {
        const float angle = randomBetween(0, 2 * PI);
        const float speed = randomBetween(SPARK_MIN_SPEED, SPARK_MAX_SPEED);
        const Vector2d velocity(std::cos(angle) * speed, std::sin(angle) * speed);
        const int life = static_cast<int>(randomBetween(SPARK_LIFE / 2.0f, SPARK_LIFE));
        particles.push_back({center, velocity, 0, life, false});
    }

    // smoke starts spread around the blast and drifts up slowly
    const int smokeCount = SMOKE_BASE + SMOKE_PER_PIP * power;
    for (int i = 0; i < smokeCount; i++) {
        const Vector2d offset(randomBetween(-radius / 2, radius / 2), randomBetween(-radius / 2, radius / 2));
        const Vector2d velocity(randomBetween(-0.3f, 0.3f), -SMOKE_RISE_SPEED * randomBetween(0.5f, 1.5f));
        const int life = static_cast<int>(randomBetween(SMOKE_LIFE / 2.0f, SMOKE_LIFE));
        particles.push_back({center.add(offset), velocity, 0, life, true});
    }
}

void Effects::popup(const Vector2d pos, const std::string &text, const unsigned int color, const int life) {
    popups.push_back({pos, text, color, 0, life});
}

bool Effects::hitStopping() const {
    return hitStopTicks > 0;
}

void Effects::tick() {
    if (hitStopTicks > 0) {
        hitStopTicks--;
    }

    //screenshake!!!
    if (shakeTicks > 0) {
        shakeTicks--;
        const float strength = shakeStrength * shakeTicks / SHAKE_TICKS;
        shakeOffsetX = static_cast<int>(std::lround(randomBetween(-strength, strength)));
        shakeOffsetY = static_cast<int>(std::lround(randomBetween(-strength, strength)));
    } else {
        shakeOffsetX = 0;
        shakeOffsetY = 0;
    }

    if (flashTicks > 0) {
        flashTicks--;
    }

    for (auto shockwave = shockwaves.begin(); shockwave != shockwaves.end();) {
        shockwave->age++;
        shockwave = shockwave->age >= SHOCKWAVE_TICKS ? shockwaves.erase(shockwave) : shockwave + 1;
    }

    for (auto particle = particles.begin(); particle != particles.end();) {
        particle->pos = particle->pos.add(particle->velocity);
        if (!particle->smoke) {
            particle->velocity = particle->velocity.scale(SPARK_DRAG);
            particle->velocity.y += SPARK_GRAVITY;
        }
        particle->age++;
        particle = particle->age >= particle->life ? particles.erase(particle) : particle + 1;
    }

    for (auto popup = popups.begin(); popup != popups.end();) {
        popup->pos.y -= POPUP_RISE_SPEED;
        popup->age++;
        popup = popup->age >= popup->life ? popups.erase(popup) : popup + 1;
    }
}

void Effects::draw() const {
    // smoke first so sparks and text are on top of it
    for (const Particle &particle : particles) {
        if (particle.smoke) {
            drawSmoke(particle);
        }
    }

    if (flashTicks > 0) {
        LCD.SetFontColor(WHITE);
        fillCircle(static_cast<int>(flashCenter.x) + shakeOffsetX, static_cast<int>(flashCenter.y) + shakeOffsetY,
                   static_cast<int>(flashRadius));
    }

    for (const Shockwave &shockwave : shockwaves) {
        const float progress = static_cast<float>(shockwave.age + 1) / SHOCKWAVE_TICKS;
        //shockwave color gradients
        if (progress < 0.33f) {
            LCD.SetFontColor(YELLOW);
        } else if (progress < 0.66f) {
            LCD.SetFontColor(ORANGE);
        } else {
            LCD.SetFontColor(0x802010);
        }
        const int centerX = static_cast<int>(shockwave.center.x) + shakeOffsetX;
        const int centerY = static_cast<int>(shockwave.center.y) + shakeOffsetY;
        const float radius = shockwave.radius * progress;
        // needed a thicker ring
        drawRing(centerX, centerY, radius);
        drawRing(centerX, centerY, radius - 1);
    }

    for (const Particle &particle : particles) {
        if (!particle.smoke) {
            drawSpark(particle);
        }
    }

    for (const Popup &popup : popups) {
        drawPopup(popup);
    }
}

void Effects::drawSpark(const Particle &spark) const {
    //more color gradeints!
    const float progress = static_cast<float>(spark.age) / spark.life;
    if (progress < 0.2f) {
        LCD.SetFontColor(WHITE);
    } else if (progress < 0.5f) {
        LCD.SetFontColor(YELLOW);
    } else if (progress < 0.8f) {
        LCD.SetFontColor(ORANGE);
    } else {
        LCD.SetFontColor(ORANGERED);
    }
    fillSquare(static_cast<int>(spark.pos.x) + shakeOffsetX, static_cast<int>(spark.pos.y) + shakeOffsetY, SPARK_SIZE);
}

void Effects::drawSmoke(const Particle &smoke) const {
    // grows and gets darker as it ages
    const float progress = static_cast<float>(smoke.age) / smoke.life;
    const int size = SMOKE_START_SIZE + static_cast<int>((SMOKE_END_SIZE - SMOKE_START_SIZE) * progress);
    const unsigned int gray = SMOKE_GRAY << 16 | SMOKE_GRAY << 8 | SMOKE_GRAY;
    LCD.SetFontColor(darken(gray, 1 - progress));
    fillSquare(static_cast<int>(smoke.pos.x) + shakeOffsetX, static_cast<int>(smoke.pos.y) + shakeOffsetY, size);
}

void Effects::drawPopup(const Popup &popup) const {
    // full color for the first half, then fades out
    const float progress = static_cast<float>(popup.age) / popup.life;
    const float brightness = progress < 0.5f ? 1.0f : (1 - progress) * 2;
    LCD.SetFontColor(darken(popup.color, brightness));

    // center the text on pos
    const int textWidth = static_cast<int>(popup.text.length()) * CHAR_WIDTH;
    int left = static_cast<int>(popup.pos.x) - textWidth / 2 + shakeOffsetX;
    int top = static_cast<int>(popup.pos.y) - CHAR_HEIGHT / 2 + shakeOffsetY;
    //keep text on screen
    left = std::max(0, std::min(LCD_WIDTH - textWidth, left));
    top = std::max(0, std::min(LCD_HEIGHT - CHAR_HEIGHT, top));
    LCD.WriteAt(popup.text, left, top);
}

void Effects::clear() {
    hitStopTicks = 0;
    shakeTicks = 0;
    shakeOffsetX = 0;
    shakeOffsetY = 0;
    flashTicks = 0;
    shockwaves.clear();
    particles.clear();
    popups.clear();
}
