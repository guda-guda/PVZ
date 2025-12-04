#pragma once
#include "Bullet_manager.h"
#include "GameState.h"
#include "Plant_manager.h"
#include "Sunshine_manager.h"
#include "Zomby_manager.h"

#include <stdio.h>
#include <tchar.h>

class Renderer {
  public:
    void drawFrame(const GameState &gameState,
                   PlantManager    &plantManager,
                   SunshineManager &sunshineManager,
                   ZombieManager   &zombieManager,
                   BulletManager   &bulletManager);

    void drawCards();
    void drawScore(const GameState &gameState);
    void drawPreview(const GameState &gameState);
};