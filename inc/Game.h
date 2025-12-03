#pragma once
#include <stdio.h>
#include <math.h>
#include <graphics.h>
#include <time.h>
#include <mmsystem.h>
#include <map>
#include <string>
#include <tchar.h>
#include "tools.h"
#include "Resources.h"
#include "Plant_manager.h"
#include "Zomby_manager.h"
#include "Sunshine_manager.h"
#include "Bullet_manager.h"
#include "GameState.h"
#include "InputController.h"
#include "Renderer.h"
#include "Scenes.h"
#include "vector2.h"
using namespace std;

class Game {
public:
    Game();
    void run();
private:
    void init();
    void update();
    void collisionCheck();
    bool checkGameOver();

    Renderer renderer;
    GameState gameState;
    PlantManager plantManager;
    ZombieManager zombieManager;
    SunshineManager sunshineManager;
    BulletManager bulletManager;
    InputController input;
};