/**
 * @brief main game file: menus, game loop, dice + chest logic, shop, HUD, etc
 * @author Dylan Walerius and Harry Zheng
 */

// include statements
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#include "FEHRandom.h"
#include "FEHLCD.h"
#include "FEHUtility.h"

#include "globals.h"
#include "BoxRenderer.h"
#include "ExplosionRenderer.h"
#include "RectangleCollider.h"
#include "UIelement.h"

#include "PermanentPlayerUpgrades.h"
#include "PlayerUpgrades.h"
#include "Ground.h"
#include "Chest.h"
#include "Dice.h"
#include "Stats.h"
#include "Save.h"
#include "Effects.h"

/**
 * struct that stores UIelements for a specific menu
 */
struct Menu {
  std::vector<UIelement *> UIelements;
};

// constants
static const int FUSE_TICKS = 50;
static const int EXPLOSION_SIZE = 32; //sprite size, NOT destruction size
static const float DROP_Y = 50;
static const float DROP_MIN_X = 81;
static const float DROP_MAX_X = 239;

static const int VOXELS_PER_COIN = 10;
static const int RUN_END_TICKS = 100;
static const int CHEST_SPACING = 70;

static const int PROSPECTOR_DICE = 2;
static const int DEPTH_CHARGE_ROWS = 15;

static int scrolledSinceChest = 0;
static int rowsScrolled = 0;

// ending, plays as text popups once the player digs to MAX_DEPTH, then the run ends
/**
 * @author Harry Zheng
 */
struct EndingLine {
  int tick;
  const char *text;
  int offsetY;
};
static const EndingLine ENDING_LINES[] = {
  {0,   "You did it. Player.", 0},
  {150, "You made it to the", 0},
  {150, "bottom of the world.", POPUP_LINE_SPACING},
  {360, "Tell me...", 0},
  {510, "Was it worth it?", 0},
};
static const int ENDING_POPUP_LIFE = 240;
static const int ENDING_POPUP_Y = 170;
static const int ENDING_TICKS = 510 + ENDING_POPUP_LIFE + 50;
static int endingTimer = -1;

// chest/net popup and upgrades
static const int EXTRA_DICE_AMOUNT = 3;
static const int PIP_DOWN_DICE = 5;
static UIelement *choiceButtons[3];
static UpgradeType offered[3];
static UIelement *faceTitle;
static bool pickingPipDown = false;
static void chooseUpgrade(int slot);
static const int FACE_X[6] = {160, 128, 192, 160, 160, 160};
static const int FACE_Y[6] = {60, 92, 92, 92, 124, 156};

// state
static Menu mainMenu;
static Menu gameMenu;
static Menu statsMenu;
static Menu creditsMenu;
static Menu howToPlayMenu;
static Menu runOverMenu;
static Menu shopMenu;
static Menu chestMenu;
static Menu faceMenu;
static Menu resetMenu;
static Menu *currentMenu = &mainMenu;

// buttons/labels
static UIelement *coinsLabel;
static UIelement *diceLabel;
static UIelement *damageButton;
static UIelement *radiusButton;
static UIelement *diceButton;
static UIelement *multiplierButton;

static UIelement *blocksStat;
static UIelement *diceStat;
static UIelement *chestsStat;
static UIelement *bestStat;
static UIelement *runBlocksLabel;
static UIelement *runOtherLabel;

// input
static bool wasTouching = false;
static UIelement *pressedElement = nullptr; // element the current press started on

static std::unique_ptr<Dice> die;
static std::unique_ptr<ExplosionRenderer> expRenderer;
static Ground ground;
static Effects effects;
static std::vector<Chest> chests;
static int diceLeft = 0;
static int leftoverVoxels = 0;
static int pendingChests = 0;
static int runEndTimer = 0;

PermanentPlayerUpgrades playerStats = {0, 0, 0, 0};
static PlayerUpgrades runUpgrades;

static FEHImage chestImages[CHEST_FRAMES];
static FEHImage pipImages[MAX_PIPS];

// methods
// main loop
static void tick_collisions();
static void tick_physics();
static void tick_background();
static void tick_foreground();
static void tick_particles();
static void tick_UI();

// background
static FEHImage backgroundImage("assets/background_dark.png");
static FEHImage creditsImage("assets/credits.png");
static int backgroundSpriteSize = 32;

// navigation
static void backToMainMenu();
static void gotoStatsMenu();
static void gotoInstructionsMenu();
static void gotocreditsMenu();
static void gotogameMenu();
static bool paused = false;
constexpr float wallHalf = 50;
constexpr float wallVisible = 10;
constexpr float halfW = LCD_WIDTH / 2.0f;
constexpr float halfH = LCD_HEIGHT / 2.0f;
static void gotoShopMenu();
static void gotoResetMenu();

// run
static void startRun();
static void spawnDie(float x);
static void tick_dice();
static void spawnChests();
static void refreshDiceLabel();

// shop
static void refreshShop();
static void buyDamage();
static void buyRadius();
static void buyDice();
static void buyCoinMultiplier();

// chest
static void offerUpgrade();
static void resumeRun();
static void pickFace(int face);
static void drawFacePips();
static void addChest(int minTop, int maxTop);
static bool chestBusy();

// stats
static Stats stats;
static void refreshStats();
static void refreshRunOver();
static void endRun();
static void tickEnding();
static void resetProgress();

// hud
static void drawHud();

static int blastGround(Vector2d pos, int roll, int damage, float radius);

/**
 * @brief creates the main menu buttons: Play, Shop, Stats, Credits, and Help
 * @author Dylan Walerius and Harry Zheng
 */
static void buildMainMenu() {
  UIelement *title = new UIelement(BLACK, WHITE, "Rock Bottom", LCD_WIDTH / 2, 50, 220, 30, nullptr);
  mainMenu.UIelements.push_back(title);
  UIelement *statsButton = new UIelement(BLACK, WHITE, "Stats", 225, 150, 110, 30, gotoStatsMenu);
  mainMenu.UIelements.push_back(statsButton);
  UIelement *creditsButton = new UIelement(BLACK, WHITE, "Credits", 95, 200, 110, 30, gotocreditsMenu);
  mainMenu.UIelements.push_back(creditsButton);
  UIelement *playButton = new UIelement(BLACK, WHITE, "Play", LCD_WIDTH / 2, 100, 100, 30, startRun);
  mainMenu.UIelements.push_back(playButton);
  UIelement *shopButton = new UIelement(BLACK, WHITE, "Shop", 95, 150, 110, 30, gotoShopMenu);
  mainMenu.UIelements.push_back(shopButton);
  UIelement *instructionsButton = new UIelement(BLACK, WHITE, "Help", 225, 200, 110, 30, gotoInstructionsMenu);
  mainMenu.UIelements.push_back(instructionsButton);
}

/**
 * @brief creates the stats screen with its four stat labels, Back, and Reset Progress
 * @author Dylan Walerius and Harry Zheng
 */
static void buildStatsMenu() {
  UIelement *titleStats = new UIelement(BLACK, WHITE, "Stats", LCD_WIDTH / 2, 45, 220, 30, nullptr);
  UIelement *backButton = new UIelement(BLACK, WHITE, "Back", 30 ,  15, 80, 30, backToMainMenu);
  blocksStat = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 80, 300, 30, nullptr);
  diceStat = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 115, 300, 30, nullptr);
  chestsStat = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 150, 300, 30, nullptr);
  bestStat = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 185, 300, 30, nullptr);
  UIelement *reset = new UIelement(BLACK, WHITE, "Reset Progress", LCD_WIDTH / 2, 222, 200, 30, gotoResetMenu);

  statsMenu.UIelements.push_back(titleStats);
  statsMenu.UIelements.push_back(backButton);
  statsMenu.UIelements.push_back(blocksStat);
  statsMenu.UIelements.push_back(diceStat);
  statsMenu.UIelements.push_back(chestsStat);
  statsMenu.UIelements.push_back(bestStat);
  statsMenu.UIelements.push_back(reset);
}

/**
 * @brief creates the confirmation screen for erasing all progress
 * @author Dylan Walerius
 */
static void buildResetMenu() {
  UIelement *title = new UIelement(BLACK, WHITE, "Erase Everything?", LCD_WIDTH / 2, 70, 240, 30, nullptr);
  UIelement *yes = new UIelement(BLACK, WHITE, "Yes", 95, 150, 100, 30, resetProgress);
  UIelement *no = new UIelement(BLACK, WHITE, "No", 225, 150, 100, 30, gotoStatsMenu);
  resetMenu.UIelements.push_back(title);
  resetMenu.UIelements.push_back(yes);
  resetMenu.UIelements.push_back(no);
}

/**
 * @brief creates the credits screen, which shows the credits image
 * @author Harry Zheng
 */
static void buildCreditsMenu() {
  UIelement *titleCredits = new UIelement(BLACK, WHITE, "Credits", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  UIelement *backButton = new UIelement(BLACK, WHITE, "Back", 40 ,  15, 80, 30, backToMainMenu);
  UIelement *credits = new UIelement(creditsImage, LCD_WIDTH/2 ,  150, 280, 160, nullptr);
  creditsMenu.UIelements.push_back(titleCredits);
  creditsMenu.UIelements.push_back(credits);
  creditsMenu.UIelements.push_back(backButton);
}

/**
 * @brief creates the How to Play screen
 * @author Harry Zheng
 */
static void buildInstructionsMenu() {
  UIelement *backButton = new UIelement(BLACK, WHITE, "Back", 40 ,  15, 80, 30, backToMainMenu);
  UIelement *titleInstructions = new UIelement(BLACK, WHITE, "How to Play", LCD_WIDTH / 2, LCD_HEIGHT * 2.5 / 12, 220, 30, nullptr);
  UIelement *Instructions = new UIelement(BLACK, WHITE, "Click top of screen", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 5, LCD_WIDTH, 30, nullptr);
  UIelement *Instructions2 = new UIelement(BLACK, WHITE, "Drop exploding dice", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 7, LCD_WIDTH, 30, nullptr);
  UIelement *Instructions3 = new UIelement(BLACK, WHITE, "Get upgrades from Chest", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 9, LCD_WIDTH, 30, nullptr);
  UIelement *Instructions4 = new UIelement(BLACK, WHITE, "Get Coins, spend in Shop", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 11, LCD_WIDTH, 30, nullptr);

  howToPlayMenu.UIelements.push_back(titleInstructions);
  howToPlayMenu.UIelements.push_back(Instructions);
  howToPlayMenu.UIelements.push_back(Instructions2);
  howToPlayMenu.UIelements.push_back(Instructions3);
  howToPlayMenu.UIelements.push_back(Instructions4);
  howToPlayMenu.UIelements.push_back(backButton);
}

/**
 * @brief creates the in-run buttons (back and dice left label)
 * @author Dylan Walerius
 */
static void buildGameMenu() {
  UIelement *backButton = new UIelement(BLACK, WHITE, "Back", 40 ,  15, 80, 30, backToMainMenu);
  diceLabel = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 15, 130, 30, nullptr);
  gameMenu.UIelements.push_back(backButton);
  gameMenu.UIelements.push_back(diceLabel);
}

/**
 * @brief creates the run over screen with stat labels, Play Again, Shop, and Main Menu
 * @author Dylan Walerius
 */
static void buildRunOverMenu() {
  runBlocksLabel = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 55, 300, 30, nullptr);
  runOtherLabel = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 85, 300, 30, nullptr);
  runOverMenu.UIelements.push_back(new UIelement(BLACK, WHITE, "Run Over", LCD_WIDTH / 2, 20, 220, 30, nullptr));
  runOverMenu.UIelements.push_back(new UIelement(BLACK, WHITE, "Play Again", LCD_WIDTH / 2, 130, 150, 30, startRun));
  runOverMenu.UIelements.push_back(new UIelement(BLACK, WHITE, "Shop", LCD_WIDTH / 2, 170, 150, 30, gotoShopMenu));
  runOverMenu.UIelements.push_back(new UIelement(BLACK, WHITE, "Main Menu", LCD_WIDTH / 2, 210, 150, 30, backToMainMenu));
  runOverMenu.UIelements.push_back(runBlocksLabel);
  runOverMenu.UIelements.push_back(runOtherLabel);
}

/**
 * @brief creates the shop screen with a button for each permanent upgrade
 * @author Dylan Walerius
 */
static void buildShopMenu() {
  UIelement *backButton = new UIelement(BLACK, WHITE, "Back", 40 ,  15, 80, 30, backToMainMenu);
  shopMenu.UIelements.push_back(backButton);
  coinsLabel = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 15, 150, 30 ,nullptr);
  damageButton = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 3, 260, 30 , buyDamage);
  radiusButton = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 5, 260, 30 , buyRadius);
  diceButton = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 7, 260, 30 , buyDice);
  multiplierButton = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 9, 260, 30 , buyCoinMultiplier);
  UIelement *shopPlay = new UIelement(BLACK, WHITE, "Play", LCD_WIDTH / 2, LCD_HEIGHT / 12 * 11, 100, 30, startRun);
  shopMenu.UIelements.push_back(coinsLabel);
  shopMenu.UIelements.push_back(damageButton);
  shopMenu.UIelements.push_back(radiusButton);
  shopMenu.UIelements.push_back(diceButton);
  shopMenu.UIelements.push_back(multiplierButton);
  shopMenu.UIelements.push_back(shopPlay);
}

/**
 * @brief creates the three upgrade choice buttons
 * @author Dylan Walerius
 */
static void buildChestMenu() {
  chestMenu.UIelements.push_back(new UIelement(BLACK, WHITE, "Chest!", LCD_WIDTH / 2, 30, 150, 30, nullptr));
  for (int i = 0; i < 3; i++) {
    // each choose button knows its slot and calls chooseUpgrade(slot) when clicked (lambda)
    choiceButtons[i] = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 80 + (45 * i), 300, 30, [i] { chooseUpgrade(i); });
    chestMenu.UIelements.push_back(choiceButtons[i]);
  }
}

/**
 * @brief creates the six buttons used to pick a face for pip up/down
 * @author Dylan Walerius
 */
static void buildFacesMenu() {
  faceTitle = new UIelement(BLACK, WHITE, "", LCD_WIDTH / 2, 20, 220, 30, nullptr);
  faceMenu.UIelements.push_back(faceTitle);
  for (int i = 0; i < 6; i++) {
    faceMenu.UIelements.push_back(new UIelement(BLACK, WHITE, "", FACE_X[i], FACE_Y[i], 32, 32, [i] { pickFace(i); }));
  }
}

/**
 * @brief opens the chest aniation frames and the pip images used for HUD
 * @author Dylan Walerius
 */
static void loadImages() {
  for (int i = 0; i < CHEST_FRAMES; i++) {
    std::string path = "assets/Chests_0" + std::to_string(i + 1) + ".png";
    chestImages[i].Open(path.c_str());
  }
  for (int i = 0; i < MAX_PIPS; i++) {
    std::string path = "DicePipsPNG/pip" + std::to_string(i + 1) + ".png";
    pipImages[i].Open(path.c_str());
  }
}

/**
 * @brief creates the left, right, and bottom walls the dice bounce off of
 * @author Harry Zheng
 */
static void buildWalls() {
  gameplay.colliders.push_back(std::make_unique<RectangleCollider>(Vector2d(10, LCD_HEIGHT/2), Vector2d(LCD_WIDTH/5, LCD_HEIGHT/2), nullptr, 0, 0, 0));
  gameplay.renderers.push_back(std::make_unique<BoxRenderer>(*gameplay.colliders.back(), SILVER));
  gameplay.colliders.push_back(std::make_unique<RectangleCollider>(Vector2d(10, LCD_HEIGHT/2), Vector2d(LCD_WIDTH * (4/5.0f), LCD_HEIGHT/2), nullptr, 0, 0, 0));
  gameplay.renderers.push_back(std::make_unique<BoxRenderer>(*gameplay.colliders.back(), SILVER));
  gameplay.colliders.push_back(std::make_unique<RectangleCollider>(Vector2d(LCD_WIDTH/2, 100), Vector2d(LCD_WIDTH/2, LCD_HEIGHT + 100), nullptr, 0, 0, 0));
  gameplay.renderers.push_back(std::make_unique<BoxRenderer>(*gameplay.colliders.back(), SILVER));
}

/**
 * @brief sets up every menu, loads the save, then runs the game loop
 * @return always 0
 * @author Dylan Walerius and Harry Zheng
 */
int main() {
  Random.Seed(); // make sure we reset random
  menus = {"menu", {}, {}, {}, {}};
  currentGameState = &menus;

  //setup
  loadImages();
  buildMainMenu();
  buildStatsMenu();
  buildCreditsMenu();
  buildInstructionsMenu();
  buildRunOverMenu();
  buildGameMenu();
  buildShopMenu();
  buildChestMenu();
  buildFacesMenu();
  buildResetMenu();
  buildWalls();
  expRenderer = std::make_unique<ExplosionRenderer>();
  backToMainMenu();
  loadGame(playerStats, stats);
  refreshStats();

  // main loop
  while (true) {
    // wipes screen so everything can be redrawn
    LCD.Clear();

    // tiles background
    tick_background();

    // freezes the game if in the chest or face menu
    bool frozen = (currentMenu == &chestMenu || currentMenu == &faceMenu);

    bool hitStopping = effects.hitStopping();

    if (!frozen && !hitStopping) {
      // the physics object owns position/rotation, the collider copies them every tick
      tick_collisions();
      tick_physics();
    }

    // draws the walls
    tick_foreground();

    // draw chests (behind ground)
    if (currentGameState == &gameplay) {
      for (Chest &chest : chests) {
        chest.draw(chestImages);
      }

      if (!hitStopping) {
        if (ground.update()) {
          for (Chest &c : chests) {
            c.moveUp(CELL_SIZE);
          }
          rowsScrolled++;
          if (runUpgrades.has(DEPTH_CHARGE_UPGRADE) && rowsScrolled % DEPTH_CHARGE_ROWS == 0) {
            diceLeft++;
            refreshDiceLabel();
          }

          // add chests as the ground scrolls up
          scrolledSinceChest += CELL_SIZE;
          if (scrolledSinceChest >= CHEST_SPACING) {
            addChest(LCD_HEIGHT - CHEST_HEIGHT - 10, LCD_HEIGHT - CHEST_HEIGHT);
            scrolledSinceChest = 0;
          }
        }
      }

      // draw the ground
      ground.draw();

      if (!frozen && !hitStopping) {
        tick_dice();
      }
      // effects
      tick_particles();
    }

    // draws menu buttons and handles clicks
    tick_UI();

    if (currentMenu == &gameMenu) {
      // hud is the die faces + coin and upgrade text
      drawHud();
    }

    if (currentMenu == &faceMenu) {
      drawFacePips();
    }

    // show the finished frame
    LCD.Update();

    // tick length = 1/100 of a second
    Sleep(10);
  }
  return 0;
}

// main loop

/**
 * @brief updates background sprites, this should be called before any other sprite updates so layers layer correctly
 * @author Harry Zheng
 */
void tick_background() {
  for (int row = 0; row < LCD_HEIGHT; row += backgroundSpriteSize) {
    for (int col = 0; col < LCD_WIDTH; col+= backgroundSpriteSize) {
      backgroundImage.Draw(col, row);
    }
  }
}

/**
 * @brief the middle layer, called after background but before particles
 * @author Harry Zheng
 */
void tick_foreground() {
  for (const auto & renderer : currentGameState->renderers) {
    renderer->tick();
  }
}

/**
 * @brief the top layer of rendering
 * @author Harry Zheng
 */
void tick_particles() {
  // effects keep going during hit stop, so the flash and shockwave play while everything else is paused
  expRenderer->tick();
  effects.draw();
  effects.tick();
}

/**
 * @brief tick physics
 * @author Harry Zheng
 */
void tick_physics() {
  if (!paused) {
    for (const auto & obj : currentGameState->physicsObjects) {
      obj->tick();
    }
  }
}

/**
 * @brief: should tick before everything pretty much
 * @author Harry Zheng
 */
void tick_collisions() {
  if (!paused) {
    RectangleCollider::solveAllCollisions(currentGameState->colliders);
  }
}

// input

/**
 * @brief drwas current menu and handles clicks
 * @author Harry Zheng
 */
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
  } else if (!touching && wasTouching && currentMenu == &gameMenu) { // only spawns a die if it wasn't on a button
    spawnDie(touchX);
  }
  wasTouching = touching;
}

// navigation

/**
 * @brief switches to the main menu
 * @author Harry Zheng
 */
void backToMainMenu() {
  // leaving a run early, save the coins and stats earned so far
  if (currentGameState == &gameplay) {
    saveGame(playerStats, stats);
  }
  currentMenu = &mainMenu;
  currentGameState = &menus;
}

/**
 * @brief switches to the stats menu
 * @author Harry Zheng
 */
void gotoStatsMenu() {
  refreshStats();
  currentMenu = &statsMenu;
}

/**
 * @brief switches to the credits menu
 * @author Harry Zheng
 */
void gotocreditsMenu() {
  currentMenu = &creditsMenu;
}

/**
 * @brief switches to the game menu
 * @author Harry Zheng
 */
void gotogameMenu() {
  currentMenu = &gameMenu;
  currentGameState = &gameplay;
}

/**
 * @brief switches to the instructions menu
 * @author Harry Zheng
 */
void gotoInstructionsMenu() {
  currentMenu = &howToPlayMenu;
}

/**
 * @brief switches to the reset menu
 * @author Dylan Walerius
 */
void gotoResetMenu() {
  currentMenu = &resetMenu;
}

/**
 * @brief resets all progress and saves
 * @author Dylan Walerius
 */
void resetProgress() {
  playerStats = {0, 0, 0, 0};
  stats = Stats();
  saveGame(playerStats, stats);
  gotoStatsMenu();
}

// run

/**
 * @brief runs one tick of the current die (landing, rolling, burning fuse, calculate damage on explosion, award coins/stats, open chests, end runs when no die left)
 * @author Dylan Walerius and Harry Zheng
 */
void tick_dice() {
  // ending
  if (rowsScrolled >= MAX_DEPTH) {
    tickEnding();
    return;
  }

  // chest logic
  bool chestOpening = false;
  for (Chest &chest : chests) {
    chest.tick();
    if (chest.isOpening()) {
      chestOpening = true;
    }
  }
  if (!chestOpening && pendingChests >0) {
    pendingChests--;
    offerUpgrade();
    return;
  }

  // can only be one die at a time
  if (die) {
    die->tick(); // moves and draws
    if (die->getPos().y > LCD_HEIGHT + 50) {
      die.reset(); // fell out of screen
    } else {
      // once die is at rest, actually decide on a roll and start its fuse
      if (die->atRest()) {
        die->roll();
        die->lightFuse(FUSE_TICKS);
      }
      // once the fuse is finished (the explosion)
      if (die->fuseFinished()) {
        // gets the last roll (needs to persist between ticks of the loop)
        int roll = die->getLastRoll();
        bool lastDie = diceLeft == 0; // last die check for last stand
        int damage = roll * playerStats.damagePerPip() * runUpgrades.damageMultiplier(roll, lastDie);
        float radius = playerStats.blastRadius() * runUpgrades.radiusMultiplier(roll);

        int vDestroyed = blastGround(die->getPos(), roll, damage, radius);
        runUpgrades.finishRoll(roll);

        // check for specific upgrade
        if (roll == 1 && runUpgrades.has(SNAKE_EYES_UPGRADE)) {
          diceLeft++;
          refreshDiceLabel();
        }
        // add voxels destroyed to stats
        stats.recordBlocks(vDestroyed);
        // leftover voxels to carry over the coins earned
        leftoverVoxels += vDestroyed;
        int coinsEarned = leftoverVoxels / VOXELS_PER_COIN * playerStats.coinMultiplier();
        playerStats.coins += coinsEarned;
        leftoverVoxels %= VOXELS_PER_COIN;
        // explode the die
        die->explode(EXPLOSION_SIZE);
        // size is passed, but again not used
        expRenderer->create(EXPLOSION_SIZE, die->getPos());
        effects.explode(die->getPos(), radius, roll);
        // floating text for what the blast got you, coins go under the block count
        if (vDestroyed > 0) {
          effects.popup(die->getPos(), "+" + std::to_string(vDestroyed), WHITE);
        }
        if (coinsEarned > 0) {
          Vector2d coinsPos = die->getPos().add(Vector2d(0, POPUP_LINE_SPACING));
          effects.popup(coinsPos, "+" + std::to_string(coinsEarned) + " coins", GOLD);
        }
        die.reset();
        // check to see if any chests got uncovered
        for (Chest &chest : chests) {
          if (chest.tryOpen(ground)) {
            pendingChests++;
            stats.recordChest();
            if (runUpgrades.has(PROSPECTOR_UPGRADE)) {
              diceLeft += PROSPECTOR_DICE;
              refreshDiceLabel();
            }
          }
        }
      }
    }
  }
  if (!die && diceLeft == 0 && pendingChests == 0 && !chestOpening) {
    runEndTimer++;
    if (runEndTimer >= RUN_END_TICKS) {
      endRun();
    }
  }
}

/**
 * @brief plays the reached-the-bottom ending one tick at a time, then ends the run
 */
void tickEnding() {
  if (endingTimer < 0) {
    endingTimer = 0;
    die.reset(); // no more blasts during the ending
  }
  for (const EndingLine &line : ENDING_LINES) {
    if (line.tick == endingTimer) {
      Vector2d pos(LCD_WIDTH / 2.0f, ENDING_POPUP_Y + line.offsetY);
      effects.popup(pos, line.text, WHITESMOKE, ENDING_POPUP_LIFE);
    }
  }
  endingTimer++;
  if (endingTimer >= ENDING_TICKS) {
    endRun();
  }
}

/**
 * @brief saves and switches to the run over screen
 */
void endRun() {
  saveGame(playerStats, stats);
  refreshRunOver();
  currentMenu = &runOverMenu;
  currentGameState = &menus;
}

/**
 * @brief damages the ground for one explosion
 * Six pack makes six small blasts in a ring
 * Quake and Deuce Drill create elipse explosions
 * @param pos center of the blast
 * @param roll the number rolled
 * @param damage the damage of the blast
 * @param radius base blast radius
 * @return number of ground voxels destroyed
 * @author Dylan Walerius
 */
int blastGround(Vector2d pos, int roll, int damage, float radius) {
  // blast for six pack
  if (roll == 6 && runUpgrades.has(SIX_PACK_UPGRADE)) {
    int destroyed = 0;
    for (int i = 0; i < 6; i++) {
      float angle = i * PI / 3;
      Vector2d spot = pos.add(Vector2d(std::cos(angle) * radius * 0.6, std::sin(angle) * radius * 0.6));
      destroyed += ground.damage(spot, radius * 0.6, damage);
    }
    return destroyed;
  }
  // blast for drill/quake
  float width = radius * runUpgrades.widthMultiplier(roll);
  float height = radius * runUpgrades.heightMultiplier(roll);
  return ground.damage(pos, width, height, damage);
}

/**
 * @brief starts a new run (resets stats, gorund, effect, dice count, upgrades, and chests)
 * @author Dylan Walerius and Harry Zheng
 */
void startRun() {
  stats.startRun();
  die.reset();
  ground.reset();
  effects.clear();
  diceLeft = playerStats.starterDicePerRun();
  leftoverVoxels = 0;
  runEndTimer = 0;
  endingTimer = -1;
  runUpgrades = PlayerUpgrades();
  rowsScrolled = 0;
  spawnChests();
  pendingChests = 0;
  refreshDiceLabel();
  gotogameMenu();
}

/**
 * @brief says whether a chest popup is waiting or a chest animation is playing
 * @author true if a chest is pending or opening
 * @author Dylan Walerius
 */
bool chestBusy() {
  if (pendingChests > 0) {
    return true;
  }
  for (Chest &chest : chests) {
    if (chest.isOpening()) {
      return true;
    }
  }
  return false;
}

/**
 * @brief drops a die if there are none, dice remain, click in drop zone, and no chest busy
 * @param x the x position clicked
 * @author Dylan Walerius
 */
void spawnDie(float x) {
  if (die || diceLeft <= 0 || endingTimer >= 0 || x < DROP_MIN_X - 15 || x > DROP_MAX_X + 15 || chestBusy()) {
    return;
  }
  x = std::max(DROP_MIN_X, std::min(x, DROP_MAX_X));
  diceLeft--;
  stats.recordDie();
  refreshDiceLabel();
  die = std::make_unique<Dice>(x, DROP_Y, runUpgrades);
  die->launch(Vector2d(0, 0));
}

/**
 * @brief updates the dice left lable
 * @author Dylan Walerius
 */
void refreshDiceLabel() {
  diceLabel->SetText("Dice: " + std::to_string(diceLeft));
}

// shop

/**
 * build the text for a shop button
 * @param name the upgrade name
 * @param level the current level
 * @return text for the upgrade
 * @author Dylan Walerius and Harry Zheng
 */
static std::string upgradeLabel(const std::string &name, int level) {
  std::string price;
  if (level >= MAX_UPGRADE_LEVEL) {
    price = "MAX";
  } else {
    if (name == "Coins") {
      price = std::to_string(PermanentPlayerUpgrades::upgradeMultiplierCost(level));
    }else {
      price = std::to_string(PermanentPlayerUpgrades::upgradeCost(level));
    }
  }
  return name + " Lv " + std::to_string(level) + "   " + price;
}

/**
 * @brief updates the coin label and every shop button's level and price
 * @author Dylan Walerius and Harry Zheng
 */
void refreshShop() {
  coinsLabel->SetText("Coins " + std::to_string(playerStats.coins));
  damageButton->SetText(upgradeLabel("Damage", playerStats.damagePerPipsLevel));
  radiusButton->SetText(upgradeLabel("Radius", playerStats.explosionRadiusLevel));
  diceButton->SetText(upgradeLabel("Dice", playerStats.starterDicePerRunLevel));
  multiplierButton->SetText(upgradeLabel("Coins", playerStats.coinMultiplierLevel));
}

/**
 * @brief buys a damage level, saves, and refreshes the shop
 * @author Dylan Walerius
 */
void buyDamage() {
  playerStats.buy(playerStats.damagePerPipsLevel, false);
  saveGame(playerStats, stats);
  refreshShop();
}

/**
 * @brief buys a radius level, saves, and refreshes the shop
 * @author Dylan Walerius
 */
void buyRadius() {
  playerStats.buy(playerStats.explosionRadiusLevel, false);
  saveGame(playerStats, stats);
  refreshShop();
}

/**
 * @brief buys a dice level, saves, and refreshes the shop
 * @author Dylan Walerius
 */
void buyDice() {
  playerStats.buy(playerStats.starterDicePerRunLevel, false);
  saveGame(playerStats, stats);
  refreshShop();
}

/**
 * @brief buys a coin level, saves, and refreshes the shop
 * @author Harry Zheng
 */
void buyCoinMultiplier() {
  playerStats.buy(playerStats.coinMultiplierLevel, true);
  saveGame(playerStats, stats);
  refreshShop();
}

/**
 * @brief navigates to shop menu and refreshes it
 * @author Dylan Walerius
 */
void gotoShopMenu() {
  refreshShop();
  currentMenu = &shopMenu;
}

/**
 * @brief picks up to three different random upgrades that are allowed to be offered, puts them on chest pop up, shows pop up
 * @author Dylan Walerius
 */
void offerUpgrade() {
  std::vector<UpgradeType> pool;
  // if it is a valid upgrade to offer, add it to the pool
  for (int i = 0; i < UPGRADE_COUNT; i++) {
    UpgradeType type = static_cast<UpgradeType>(i);
    if (runUpgrades.canOffer(type)) {
      pool.push_back(type);
    }
  }
  for (int i = 0; i < 3; i++) {
    bool available = !pool.empty();
    choiceButtons[i]->SetRendering(available);
    if (available) {
      // pick 3 random upgrades out of the pool (remove it once its added to avoid duplicates)
      int pick = Random.RandInt() % pool.size();
      offered[i] = pool[pick];
      choiceButtons[i]->SetText(UPGRADE_INFO[offered[i]].label);
      pool.erase(pool.begin() + pick);
    }
  }
  currentMenu = &chestMenu;
}

/**
 * @brief applies the upgrade in teh chosen slot
 * @param slot which of the 3 buttons was clicked
 * @author Dylan Walerius
 */
void chooseUpgrade(int slot) {
  UpgradeType type = offered[slot];
  if (type == PIP_UP_UPGRADE || type == PIP_DOWN_UPGRADE) {
    pickingPipDown = type == PIP_DOWN_UPGRADE;
    faceTitle->SetText(pickingPipDown ? "Pip Down" : "Pip Up");
    currentMenu = &faceMenu;
    return;
  }
  if (type == EXTRA_DICE_UPGRADE) {
    diceLeft += EXTRA_DICE_AMOUNT;
  } else {
    runUpgrades.owned[type] = true;
  }
  resumeRun();
}

/**
 * @brief shows the next pending chest poup or returns to game
 * @author Dylan Walerius
 */
void resumeRun() {
  if (pendingChests > 0) {
    pendingChests--;
    offerUpgrade();
    return;
  }
  runEndTimer = 0;
  refreshDiceLabel();
  currentMenu = &gameMenu;
}

/**
 * @brief applies Pip Up/down to chosen face and gives +dice for Pip Down
 * @param face index of the face clicked (0-5)
 * @author Dylan Walerius
 */
void pickFace(int face) {
  // dont allow them to pick a face thats maxed (pip up) or min (pip down)
  bool changed = pickingPipDown ? runUpgrades.pipDown(face) : runUpgrades.pipUp(face);
  if (!changed) {
    return;
  }
  if (pickingPipDown) {
    diceLeft += PIP_DOWN_DICE;
  }
  resumeRun();
}

/**
 * @brief draws the current pip image on each face button in face picker
 * @author Dylan Walerius
 */
void drawFacePips() {
  for (int i = 0; i < 6; i++) {
    pipImages[runUpgrades.faceValues[i] - 1].Draw(FACE_X[i] - 7, FACE_Y[i] - 7);
  }
}

/**
 * @brief places 2 starting chests (top half and bottom half)
 * @author Dylan Walerius
 */
void spawnChests() {
  chests.clear();
  scrolledSinceChest = 0;
  int mid = GROUND_TOP + GROUND_HEIGHT / 2;
  addChest(GROUND_TOP + 20, mid - CHEST_HEIGHT);
  addChest(mid, LCD_HEIGHT - CHEST_HEIGHT);
}

/**
 * @brief adds a chest in a random x posistion and y position between params
 * @param minTop the highest allowed y
 * @param maxTop lowest allowed y
 * @author Dylan Walerius
 */
void addChest(int minTop, int maxTop) {
  int left = GRID_LEFT + Random.RandInt() % (GROUND_WIDTH - CHEST_WIDTH);
  int top = minTop + Random.RandInt() % (maxTop - minTop + 1);
  chests.push_back(Chest(left, top));
}

/**
 * @brief updates lifetime stats labels
 * @author Dylan Walerius
 */
void refreshStats() {
  blocksStat->SetText("Blocks blown up: " + std::to_string(stats.lifetime.blocksBlownUp));
  diceStat->SetText("Dice thrown: " + std::to_string(stats.lifetime.diceThrown));
  chestsStat->SetText("Chests opened: " + std::to_string(stats.lifetime.chestsOpened));
  bestStat->SetText("Best run: " + std::to_string(stats.bestRun));
}

/**
 * @brief updates the run over labels with this run's stats
 * @author Dylan Walerius
 */
void refreshRunOver() {
  runBlocksLabel->SetText("Blocks: " + std::to_string(stats.run.blocksBlownUp));
  runOtherLabel->SetText("Dice: " + std::to_string(stats.run.diceThrown) + " Chests: " + std::to_string(stats.run.chestsOpened));
}

/**
 * draw six die faces and upgrades owned
 * @author Dylan Walerius
 */
void drawHud() {
  LCD.SetFontColor(WHITE);
  for (int i = 0; i< 6; i++) {
    int x = 27 + (FACE_X[i] - 160) / 32 * 18;
    int y = 50 + (FACE_Y[i] - 60) / 32 * 18;
    LCD.DrawRectangle(x - 9, y - 9, 18, 18);
    pipImages[runUpgrades.faceValues[i] - 1].Draw(x - 7, y - 7);
  }

  int shown = 0;
  for (int i = SNAKE_EYES_UPGRADE; i < UPGRADE_COUNT; i++) {
    if (runUpgrades.owned[i]) {
      std::string tag = UPGRADE_INFO[i].tag;
      if (i == HIGH_FIVE_UPGRADE && runUpgrades.highFiveCharged) {
        tag += "*";
      }
      LCD.WriteAt(tag.c_str(), 268 + (shown / 8) * 28, 85 + (shown % 8) * 18);
      shown ++;
    }
  }
}