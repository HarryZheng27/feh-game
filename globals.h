//
// Created by harry on 12/2/2026.
//

#ifndef SDP_SIMULATOR_GLOBALS_H
#define SDP_SIMULATOR_GLOBALS_H

#pragma once
#include <memory>
#include <vector>

#include "RectangleCollider.h"

extern std::vector<std::unique_ptr<RectangleCollider>> collidersListGlobal;

#endif //SDP_SIMULATOR_GLOBALS_H
