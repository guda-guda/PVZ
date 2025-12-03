#include "plant.h"
#include "Bullet_manager.h"
#include "Sunshine_manager.h"
#include "Zomby.h"
#include "Resources.h"
#include "tools.h"
#include <mmsystem.h>

// ====== Plant 基类实现 ======
Plant::Plant(int typeID,int r,int c,int hp)
    : type(typeID),
      x(0),
      y(0),
      row(r),
      col(c),
      frameIndex(0),
      animTick(0),
      blood(hp),
      isDead(false),
      bulletMgr(nullptr),
      sunMgr(nullptr)
{
    x = 250 - 112 + c * 82.5;
    y = 175 + r * 105 + 10;
}

Plant::~Plant() {}

void Plant::update() {
    ++animTick;
    if (animTick % 3 == 0) {
        ++frameIndex;
    }
}

bool Plant::interactWithZombie(Zm* zm) {
    return false;
}

void Plant::takeDamage(int dmg) {
    blood -= dmg;
    if (blood <= 0) {
        isDead = true;
    }
}

void Plant::getDrawOffset(int& dx,int& dy) {
    dx = 0;
    dy = 0;
}

IMAGE* Plant::getCurrentImage() {
    extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
    extern int plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];

    IMAGE* img = nullptr;
    int count = plantFrames[type] > 0 ? plantFrames[type] : 20;
    int idx   = frameIndex % count;
    img       = imgPlant[type][idx];

    if (!img) {
        for (int k = idx; k >= 0 && !img; --k) {
            img = imgPlant[type][k];
        }
    }
    if (!img) {
        for (int k = 0; k < 20 && !img; ++k) {
            img = imgPlant[type][k];
        }
    }
    return img;
}

// ====== Peashooter ======
Peashooter::Peashooter(int r,int c)
    : Plant(WAN_DOU, r, c, 100),
      shootTimer(0)
{}

void Peashooter::createBullet() {
    if (!bulletMgr) return;

    extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];

    int plantW = imgPlant[WAN_DOU][0]->getwidth();
    int startX = this->x + plantW - 10;
    int startY = this->y + 5;

    bulletMgr->spawnBullet(this->row, startX, startY, 10);
    mciSendStringA("play res/audio/shoop.mp3", NULL, 0, NULL);
}

void Peashooter::shoot() {
    ++shootTimer;
    if (shootTimer > 120) {
        shootTimer = 0;
        createBullet();
    }
}

// ====== Sunflower ======
Sunflower::Sunflower(int r,int c)
    : Plant(XIANG_RI_KUI, r, c, 80),
      sunTimer(0)
{}

void Sunflower::createSun() {
    if (!sunMgr) return;

    extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
    int plantH = imgPlant[XIANG_RI_KUI][0]->getheight();

    sunMgr->spawnSunFromPlant(this->x, this->y, plantH);
}

void Sunflower::update() {
    Plant::update();
    ++sunTimer;
    if (sunTimer > 300) {
        sunTimer = 0;
        createSun();
    }
}
