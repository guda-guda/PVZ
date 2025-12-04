#pragma once
#include "GameState.h"
#include "Plant_manager.h"
#include "Sunshine_manager.h"

#include <graphics.h>

class InputController {
  public:
    void handleInput(GameState &gameState, PlantManager &plantManager, SunshineManager &sunshineManager);
};