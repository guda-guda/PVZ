#pragma once
#include "Bullet_manager.h"
#include "GameState.h"
#include "InputController.h"
#include "Plant_manager.h"
#include "Renderer.h"
#include "Resources.h"
#include "Scenes.h"
#include "Sunshine_manager.h"
#include "Zomby_manager.h"
#include "tools.h"
#include "vector2.h"

#include <graphics.h>
#include <map>
#include <math.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string>
#include <tchar.h>
#include <time.h>
using namespace std;

class Game {
  public:
    Game();
    void run();

  private:
    void init();
    void update();
    void collisionCheck();

    enum class RoundResult { Restart,BackToMenu,Exit};
    RoundResult runOneRound();
    RoundResult showGameOverMenu(bool win);
    void resertRoundState();

    Renderer        renderer;
    GameState       gameState;
    PlantManager    plantManager;
    ZombieManager   zombieManager;
    SunshineManager sunshineManager;
    BulletManager   bulletManager;
    InputController input;
};