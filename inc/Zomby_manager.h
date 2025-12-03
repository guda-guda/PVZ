#pragma once
#include "Zomby.h"
#include "tools.h"
#include "Resources.h"
#include "Plant_manager.h"
#include "GameState.h"
#include <graphics.h>
#include <vector>
#include <cstdlib>

using namespace std;

//向前声明
class Bullet;

class ZombieManager{
public:
    vector<Zm*> zombies;
    int spawnTimer;//僵尸生成计时器
    
    ZombieManager(){
        spawnTimer = 0;
    }
    ~ZombieManager(){
        for(auto zm : zombies){
            delete zm;
        }
        zombies.clear();
    }
    void spawnZombies(GameState& gameState, int& killCount);
    void updateZombies(GameState& gameState, int& killCount);
    void drawZombies();
    void checkCollisionWithPlants(PlantManager& plantManager);
    void checkCollisionWithBullets(Bullet bullets[], int bulletCount);
};

