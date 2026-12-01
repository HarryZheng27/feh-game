#include <FEHLCD.h>
#include <FEHRandom.h>
#include <RectangleCollider.h>

#include "BoxRenderer.h"

static std::vector<BoxRenderer> renderers;
static std::vector<PhysicsObject> physicsObjects;

static void tick_foreground();
static void tick_particles();
static void tick_collisions();
static void tick_background();
static void tick_physics();

int main() {
  physicsObjects.emplace_back(1, false);
  RectangleCollider(Vector2d(50,50), Vector2d(10,10), &physicsObjects[0], 1, 1, 3.14/3);
  renderers.emplace_back(*RectangleCollider::colliders[0]);



  while (1) {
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
 * should tick after collisions but before rendering
 */
void tick_physics() {
  for (PhysicsObject o : physicsObjects) {
    o.tick();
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