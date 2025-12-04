#include "Zomby_manager.h"
// Spawn zombies
void ZombieManager::spawnZombies(GameState &gameState, int &killCount) {
    static int spawnInterval = 700; // spawn interval
    static int totalSpawned  = 0;

    if (zombies.size() >= ZM_MAX) {
        return;
    }

    if (++spawnTimer < spawnInterval) {
        return;
    }
    spawnTimer = 0;

    struct WeightRule {
        int weight;
    };
    static const WeightRule rules[ZM_COUNT] = {
        {60}, // normal
        {25}, // conehead
        {15}  // bucket
    };

    int weights[ZM_COUNT] = {0};
    int totalWeight       = 0;
    for (int i = 0; i < ZM_COUNT; ++i) {
        weights[i] = rules[i].weight;
        totalWeight += weights[i];
    }

    int roll = rand() % totalWeight;
    int type = 0;
    for (int i = 0, acc = 0; i < ZM_COUNT; ++i) {
        acc += weights[i];
        if (roll < acc) {
            type = i;
            break;
        }
    }

    int row   = rand() % 3;
    Zm *newZm = nullptr;
    if (type == ZM_BUCKET) {
        newZm = new BucketZm(row);
    } else if (type == ZM_CONEHEAD) {
        newZm = new ConeHeadZm(row);
    } else {
        newZm = new NormalZm(row);
    }
    zombies.push_back(newZm);
    ++totalSpawned;

    // 固定低频刷新，保持节奏平缓
    int intervalBase  = 700;
    int intervalRange = 200;
    spawnInterval     = intervalBase + rand() % intervalRange;
}

// Update zombies
void ZombieManager::updateZombies(GameState &gameState, int &killCount) {
    for (auto it = zombies.begin(); it != zombies.end();) {
        (*it)->update();
        if ((*it)->x < -50 && !(*it)->isDead) {
            gameState.gameStatus = FAIL;
        }
        if ((*it)->toDelete) {
            if ((*it)->isDead) {
                ++killCount;
            }
            delete *it;
            it = zombies.erase(it);
        } else {
            ++it;
        }
    }
    // simple win condition: 达到既定击杀数即胜利
    if (killCount >= 30 && gameState.gameStatus == GOING) {
        gameState.gameStatus = WIN;
    }
}

// Draw zombies
void ZombieManager::drawZombies() {
    for (auto z : zombies) {
        IMAGE *img  = nullptr;
        int    type = z->type;
        if (type < 0 || type >= ZM_COUNT)
            continue;
        int wCount = zmWalkFrames[type] > 0 ? zmWalkFrames[type] : 22;
        int dCount = zmDeadFrames[type] > 0 ? zmDeadFrames[type] : 20;
        int eCount = zmEatFrames[type] > 0 ? zmEatFrames[type] : 21;
        int sCount = zmStandFrames[type] > 0 ? zmStandFrames[type] : 11;
        if(wCount<=0 || dCount<=0 || eCount<=0 || sCount<=0){
            continue;
        }
        if (z->isDead) {
            img = &imgZmDead[type][z->frameIndex % dCount];
        } else if (z->isEating) {
            img = &imgZmEat[type][z->frameIndex % eCount];
        } else {
            img = &imgZM[type][z->frameIndex % wCount];
        }
        if (img != nullptr) {
            putimagePNG(z->x, z->y, img);
        }
    }
}

// Check collisions with plants
void ZombieManager::checkCollisionWithPlants(PlantManager &plantManager) {
    for (auto z : zombies) {
        if (z->isDead)
            continue;

        int  r          = z->row;
        bool isTouching = false;

        for (int c = 0; c < 9; c++) {
            Plant *p = plantManager.getPlant(r, c);
            if (p == nullptr || p->isDead)
                continue;

            int plantX = p->x;
            int zmX    = z->x + 60; // attack point closer to sprite center
            int plantW = 70;
            if (zmX > plantX && zmX < plantX + plantW) {
                isTouching   = true;
                bool handled = p->interactWithZombie(z);
                if (!handled && z->frameIndex % 10 == 0) {
                    z->isEating = true;
                    p->takeDamage(z->damage);
                } else if (!handled) {
                    z->isEating = true; // keep eating until damage tick hits
                }
                break;
            }
        }
        if (!isTouching) {
            z->isEating = false;
        }
    }
}

// Check collisions with bullets
void ZombieManager::checkCollisionWithBullets(Bullet bullets[], int maxBullets) {
    for (int i = 0; i < maxBullets; i++) {
        if (!bullets[i].used || bullets[i].blast)
            continue;
        for (auto z : zombies) {
            if (z->isDead)
                continue;
            if (z->row != bullets[i].row)
                continue;
            // simple AABB-ish check
            if (bullets[i].x > z->x + 40 && bullets[i].x < z->x + 80) {
                bullets[i].blast = true;
                bullets[i].speed = 0;

                z->takeDamage(bullets[i].damage);
                break;
            }
        }
    }
}
