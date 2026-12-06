#include <FEHLCD.h>
#include <FEHRandom.h>
#include <memory>
#include <RectangleCollider.h>
#include <Dice.h>
#include <ExplosionRenderer.h>

#include "BoxRenderer.h"
#include "FEHUtility.h"
#include "globals.h"
#include "UIelement.h"
#include "Ground.h"

static std::unique_ptr<Dice> die;
static std::unique_ptr<ExplosionRenderer> expRenderer;
static const int FUSE_TICKS = 10;
static const int EXPLOSION_SIZE = 32; //sprite size, NOT destruction size
struct Menu {
  std::vector<UIelement *> UIelements;
};
static void tick_dice();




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
static void spawnBox();
static Menu mainMenu;
static Menu statsMenu;
static Menu howToPlayMenu;
static Menu creditsMenu;
static Menu gameMenu;
static Menu *currentMenu = &mainMenu;
static Ground ground;
static bool wasTouching = false;
static bool paused = false;
static UIelement *pressedElement = nullptr; // element the current press started on
constexpr float wallHalf = 50;
constexpr float wallVisible = 10;
constexpr float halfW = LCD_WIDTH / 2.0f;
constexpr float halfH = LCD_HEIGHT / 2.0f;
static const int DAMAGE_PER_PIP = 15;
static const int BLAST_RADIUS = 5; // per pip
static constexpr int BASE_DAMAGE = 30;
static constexpr int BASE_BLAST_RADIUS = 20;


int main() {
  Random.Seed(); // make sure we reset random
  menus = {"menu", {}, {}, {}, {}};
  currentGameState = &menus;
  // the physics object owns position/rotation, the collider copies them every tick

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
  UIelement *backButtonSmall = new UIelement(, 40 ,  15, 80, 30, backToMainMenu);

  statsMenu.UIelements.push_back(titleStats);
  statsMenu.UIelements.push_back(backButton);
  statsMenu.UIelements.push_back(blocksBlownUpStat);
  statsMenu.UIelements.push_back(upgradesGottenStat);
  statsMenu.UIelements.push_back(diceThrownStat);

  UIelement *titleCredits = new UIelement(BLACK, WHITE, "Credits", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);

  creditsMenu.UIelements.push_back(titleCredits);
  creditsMenu.UIelements.push_back(backButton);

  UIelement *spawnButton = new UIelement(BLACK, WHITE, "Spawn", LCD_WIDTH - 40 ,  15, 80, 30, spawnBox);
  gameMenu.UIelements.push_back(backButton);
  gameMenu.UIelements.push_back(spawnButton);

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


  gameplay.colliders.push_back(std::make_unique<RectangleCollider>(Vector2d(10, LCD_HEIGHT/2), Vector2d(LCD_WIDTH/5, LCD_HEIGHT/2), nullptr, 0, 0, 0));
  gameplay.renderers.push_back(std::make_unique<BoxRenderer>(*gameplay.colliders.back(), SILVER));
  gameplay.colliders.push_back(std::make_unique<RectangleCollider>(Vector2d(10, LCD_HEIGHT/2), Vector2d(LCD_WIDTH * (4/5.0f), LCD_HEIGHT/2), nullptr, 0, 0, 0));
  gameplay.renderers.push_back(std::make_unique<BoxRenderer>(*gameplay.colliders.back(), SILVER));

  expRenderer = std::make_unique<ExplosionRenderer>();
  backToMainMenu();
  while (true) {
    LCD.Clear();
    tick_collisions();
    tick_physics();
    tick_foreground();
    if (currentGameState == &gameplay) {
      ground.update();
      ground.draw();
      tick_dice();
    }
    tick_UI();
    LCD.Update();
    Sleep(10);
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
  for (const auto & renderer : currentGameState->renderers) {
    renderer->tick();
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
  if (!paused) {
    for (const auto & obj : currentGameState->physicsObjects) {
      obj->tick();
    }
  }
}

/**
 * should tick before everything pretty much
 */
void tick_collisions() {
  if (!paused) {
    RectangleCollider::solveAllCollisions(currentGameState->colliders);
  }
}

void tick_UI() {
  int touchX, touchY;
  const bool touching = LCD.Touch(&touchX, &touchY, false); // needs to be false, otherwise we double draw frames

  if (touching && !wasTouching) {
    // when pressed store which button was pressed
    pressedElement = nullptr;
    for (UIelement *obj : currentMenu->UIelements) {
      if (obj->isClickable() && obj->contains(touchX, touchY)) {
        pressedElement = obj;
        break;
      }
    }
  }

  // show pressed state only while held AND still over the button
  if (pressedElement) {
    pressedElement->SetPressed(touching && pressedElement->contains(touchX, touchY));
  }

  for (UIelement *obj : currentMenu->UIelements) {
    obj->render();
  }

  if (!touching && wasTouching && pressedElement) {
    // released: fire only if released on the same button the press began on
    UIelement *released = pressedElement;
    pressedElement = nullptr;
    released->SetPressed(false);
    if (released->contains(touchX, touchY)) {
      released->click();
    }
  }
  wasTouching = touching;
}

void gotoStatsMenu() {
  currentMenu = &statsMenu;
}

void backToMainMenu() {
  currentMenu = &mainMenu;
  currentGameState = &menus;
}

void gotocreditsMenu() {
  currentMenu = &creditsMenu;
}

void gotogameMenu() {
  currentMenu = &gameMenu;
  currentGameState = &gameplay;
}

void spawnBox() {
  die = std::make_unique<Dice>(150, 50);  // replaces any die already out
  die->launch(Vector2d(-1, 0));
}

void gotoInstructionsMenu() {
  currentMenu = &howToPlayMenu;
}

void tick_dice() {
  if (die) {
    die->tick();
    if (die->getPos().y > LCD_HEIGHT + 50) {
      die.reset(); // fell out of screen
    } else {
      if (die->atRest()) {
        die->roll();
        die->lightFuse(FUSE_TICKS);
      }
      if (die->fuseFinished()) {
        die->explode(EXPLOSION_SIZE);
        expRenderer->create(EXPLOSION_SIZE, die->getPos());
        ground.damage(die->getPos(), die->getLastRoll() * BLAST_RADIUS + BASE_BLAST_RADIUS, die->getLastRoll() * DAMAGE_PER_PIP + BASE_DAMAGE);
        die.reset();
      }
    }
  }
  expRenderer->tick();
}