#include <FEHLCD.h>
#include <FEHRandom.h>
#include <RectangleCollider.h>

#include "BoxRenderer.h"

static std::vector<BoxRenderer> renderers;


static void tick_foreground();
static void tick_particles();
static void tick_collisions();
static void tick_background();
static void tick_physics();

int main() {
  // the physics object owns position/rotation, the collider copies them every tick
  PhysicsObject testPhysics(50, 50, 10, true);
  testPhysics.setVelocity(Vector2d(3, 0)); // sideways push so it bounces off the side walls too
  RectangleCollider testCollider(Vector2d(10,10), Vector2d(50,50), &testPhysics, 0.6, 0.1, 0);
  renderers.emplace_back(testCollider);

  // static hollow box around the screen edges, no PhysicsObject means the collider never moves.
  // each wall is thick but mostly off screen, so a fast object can't skip past the wall's center in one tick
  // (SAT would then push it out the far side), only wallVisible pixels show on screen
  const float wallHalf = 50;
  const float wallVisible = 10;
  const float halfW = LCD_WIDTH / 2.0f;
  const float halfH = LCD_HEIGHT / 2.0f;
  RectangleCollider floorWall(Vector2d(halfW + 2 * wallHalf, wallHalf), Vector2d(halfW, LCD_HEIGHT - wallVisible + wallHalf), nullptr, 0, 0, 0);
  RectangleCollider ceilingWall(Vector2d(halfW + 2 * wallHalf, wallHalf), Vector2d(halfW, wallVisible - wallHalf), nullptr, 0, 0, 0);
  RectangleCollider leftWall(Vector2d(wallHalf, halfH + 2 * wallHalf), Vector2d(wallVisible - wallHalf, halfH), nullptr, 0, 0, 0);
  RectangleCollider rightWall(Vector2d(wallHalf, halfH + 2 * wallHalf), Vector2d(LCD_WIDTH - wallVisible + wallHalf, halfH), nullptr, 0, 0, 0);
  renderers.emplace_back(floorWall, GRAY);
  renderers.emplace_back(ceilingWall, GRAY);
  renderers.emplace_back(leftWall, GRAY);
  renderers.emplace_back(rightWall, GRAY);



  while (1) {
    LCD.Clear();
    tick_collisions();
    tick_physics();
    tick_foreground();
    LCD.Update();
  }
  return 0;
}

/**
 * updates background sprites, this should be called before any other sprite updates so layers layer correctly
 */
void tick_background() {

}

/**
 * the middle layer, called after background but before particles
 */
void tick_foreground() {
  for (auto & renderer : renderers) {
    renderer.tick();
  }
}

/**
 * the top layer of rendering
 */
void tick_particles() {

}

/**
 * tick physics
 */
void tick_physics() {
  for (PhysicsObject *obj : PhysicsObject::physics_objects) {
    obj->tick();
  }
}

/**
 * should tick before everything pretty much
 */
void tick_collisions() {
  for (RectangleCollider *collider : RectangleCollider::colliders) {
    collider->tick();
  }
}