#include <FEHLCD.h>
#include <FEHRandom.h>
#include <RectangleCollider.h>

#include "BoxRenderer.h"
#include "UIelement.h"

static std::vector<BoxRenderer> renderers;
struct Menu {
  std::vector<UIelement *> UIelements;
};


static void tick_foreground();
static void tick_particles();
static void tick_collisions();
static void tick_background();
static void tick_physics();
static void tick_UI();
static void backToMainMenu();
static void gotoStatsMenu();
static void gotoInstructionsMenu();
static void gotocreditsMenu();
static void gotogameMenu();
static Menu mainMenu;
static Menu statsMenu;
static Menu howToPlayMenu;
static Menu creditsMenu;
static Menu gameMenu;
static Menu *currentMenu = &mainMenu;
static bool wasTouching = false;

int main() {

  UIelement *title = new UIelement(BLACK, WHITE, "Rock Bottom", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  mainMenu.UIelements.push_back(title);
  UIelement *statsButton = new UIelement(BLACK, WHITE, "Stats", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 5, 100, 30, gotoStatsMenu);
  mainMenu.UIelements.push_back(statsButton);
  UIelement *creditsButton = new UIelement(BLACK, WHITE, "Credits", LCD_WIDTH / 2, LCD_HEIGHT / 12*7, 100, 30, gotocreditsMenu);
  mainMenu.UIelements.push_back(creditsButton);
  UIelement *playButton = new UIelement(BLACK, WHITE, "Play", LCD_WIDTH / 2, LCD_HEIGHT / 12*9, 100, 30, gotogameMenu);
  mainMenu.UIelements.push_back(playButton);
  UIelement *instructionsButton = new UIelement(BLACK, WHITE, "Instructions", LCD_WIDTH / 2, LCD_HEIGHT / 12*11, 150, 30, gotoInstructionsMenu);
  mainMenu.UIelements.push_back(instructionsButton);

  UIelement *titleStats = new UIelement(BLACK, WHITE, "Stats", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  UIelement *blocksBlownUpStat = new UIelement(BLACK, WHITE, "Blocks Blown up: 376", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 5, 300, 30, nullptr);
  UIelement *upgradesGottenStat = new UIelement(BLACK, WHITE, "Upgrades Gotten: 8", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 7, 300, 30, nullptr);
  UIelement *diceThrownStat = new UIelement(BLACK, WHITE, "Dice Thrown: 128", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 9, 300, 30, nullptr);
  UIelement *backButton = new UIelement(BLACK, WHITE, "Back", 40 ,  15, 80, 30, backToMainMenu);
  statsMenu.UIelements.push_back(titleStats);
  statsMenu.UIelements.push_back(backButton);
  statsMenu.UIelements.push_back(blocksBlownUpStat);
  statsMenu.UIelements.push_back(upgradesGottenStat);
  statsMenu.UIelements.push_back(diceThrownStat);

  UIelement *titleCredits = new UIelement(BLACK, WHITE, "Credits", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  creditsMenu.UIelements.push_back(titleCredits);
  creditsMenu.UIelements.push_back(backButton);

  UIelement *titleGame = new UIelement(BLACK, WHITE, "Game :>", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  gameMenu.UIelements.push_back(titleGame);
  gameMenu.UIelements.push_back(backButton);

  UIelement *titleInstructions = new UIelement(BLACK, WHITE, "How to Play", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  UIelement *Instructions = new UIelement(BLACK, WHITE, "Click top of screen", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 5, LCD_WIDTH, 30, nullptr);
  UIelement *Instructions2 = new UIelement(BLACK, WHITE, "Drop exploding dice", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 7, LCD_WIDTH, 30, nullptr);
  UIelement *Instructions3 = new UIelement(BLACK, WHITE, "Get upgrades from Geodes", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 9, LCD_WIDTH, 30, nullptr);
  UIelement *Instructions4 = new UIelement(BLACK, WHITE, "Prestige for more upgrades", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 11, LCD_WIDTH, 30, nullptr);

  howToPlayMenu.UIelements.push_back(titleInstructions);
  howToPlayMenu.UIelements.push_back(Instructions);
  howToPlayMenu.UIelements.push_back(Instructions2);
  howToPlayMenu.UIelements.push_back(Instructions3);
  howToPlayMenu.UIelements.push_back(Instructions4);
  howToPlayMenu.UIelements.push_back(backButton);

  // the physics object owns position/rotation, the collider copies them every tick
  // PhysicsObject testPhysics(50, 50, 10, true);
  // testPhysics.setVelocity(Vector2d(3, 0)); // sideways push so it bounces off the side walls too
  // RectangleCollider testCollider(Vector2d(10,10), Vector2d(50,50), &testPhysics, 0.6, 0.1, 0);
  // renderers.emplace_back(testCollider);

  // debug
  // const float wallHalf = 50;
  // const float wallVisible = 10;
  // const float halfW = LCD_WIDTH / 2.0f;
  // const float halfH = LCD_HEIGHT / 2.0f;
  // RectangleCollider floorWall(Vector2d(halfW + 2 * wallHalf, wallHalf), Vector2d(halfW, LCD_HEIGHT - wallVisible + wallHalf), nullptr, 0, 0, 0);
  // RectangleCollider ceilingWall(Vector2d(halfW + 2 * wallHalf, wallHalf), Vector2d(halfW, wallVisible - wallHalf), nullptr, 0, 0, 0);
  // RectangleCollider leftWall(Vector2d(wallHalf, halfH + 2 * wallHalf), Vector2d(wallVisible - wallHalf, halfH), nullptr, 0, 0, 0);
  // RectangleCollider rightWall(Vector2d(wallHalf, halfH + 2 * wallHalf), Vector2d(LCD_WIDTH - wallVisible + wallHalf, halfH), nullptr, 0, 0, 0);
  // renderers.emplace_back(floorWall, GRAY);
  // renderers.emplace_back(ceilingWall, GRAY);
  // renderers.emplace_back(leftWall, GRAY);
  // renderers.emplace_back(rightWall, GRAY);


  backToMainMenu();
  while (1) {
    LCD.Clear();
    tick_collisions();
    tick_physics();
    tick_foreground();
    tick_UI();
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

void tick_UI() {
  for (UIelement *obj : currentMenu->UIelements) {
    obj->render();
  }

  int touchX, touchY;
  const bool touching = LCD.Touch(&touchX, &touchY, false); // needs to be false, otherwise we double draw frames
  const bool justPressed = touching && !wasTouching; // debounce time of one frame/tick
  wasTouching = touching;
  if (!justPressed) {
    return;
  }

  for (UIelement *obj : currentMenu->UIelements) {
    if (obj->handleClick(touchX, touchY)) {
      break;
    }
  }
}

void gotoStatsMenu() {
  currentMenu = &statsMenu;
}

void backToMainMenu() {
  currentMenu = &mainMenu;
}

void gotocreditsMenu() {
  currentMenu = &creditsMenu;
}

void gotogameMenu() {
  currentMenu = &gameMenu;
}

void gotoInstructionsMenu() {
  currentMenu = &howToPlayMenu;
}
