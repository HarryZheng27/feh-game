//
// Created by harry on 12/4/2026.
//

#pragma once
#include <memory>
#include <string>
#include <vector>

#include "BoxRenderer.h"
#include "UIelement.h"
#include "PhysicsObject.h"
#include "RectangleCollider.h"

class UIelement;

struct GameState {
    std::string name;
    std::vector<std::unique_ptr<BoxRenderer>> renderers;
    std::vector<std::unique_ptr<PhysicsObject>> physicsObjects;
    std::vector<std::unique_ptr<UIelement>> UIelements;
    std::vector<std::unique_ptr<RectangleCollider>> colliders;
};

extern GameState gameplay;
extern GameState upgrade;
extern GameState prestigeUpgrade;
extern GameState menus;
extern GameState *currentGameState;
