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
// ====== Chomper (食人花) ======
void Chomper::update() {
        ++animTick;

        if (state == CHOMPER_ATTACK) {
            if (animTick % 4 == 0) {
                ++frameIndex;
            }
            if (frameIndex >= 8) {
                state       = CHOMPER_DIGEST;
                frameIndex  = 0;
                digestTimer = 0;
                animTick    = 0;
            }
            return;
        }

        if (state == CHOMPER_DIGEST) {
            if (animTick % 5 == 0) {
                frameIndex = (frameIndex + 1) % 6;
            }
            ++digestTimer;
            if (digestTimer > 1000) {
                digestTimer = 0;
                state       = CHOMPER_IDLE;
                frameIndex  = 0;
                animTick    = 0;
            }
            return;
        }

        // idle
        if (animTick % 4 == 0) {
            frameIndex = (frameIndex + 1) % 13;
        }
    }

bool Chomper::interactWithZombie(Zm* zm) {
        if (state != CHOMPER_IDLE) {
            return false;
        }

        int dist = zm->x - (this->x + 20); // 咬合点靠近嘴部
        if (dist > -40 && dist < 90) {
            mciSendStringA("play res/chomper_bite.mp3", NULL, 0, NULL);

            zm->blood    = 0;
            zm->isDead   = true;
            zm->isEating = false;
            zm->frameIndex = 0;
            zm->animTick   = 0;

            state       = CHOMPER_ATTACK;
            frameIndex  = 0;
            animTick    = 0;
            digestTimer = 0;

            return true;
        }
        return false;
}

IMAGE* Chomper::getCurrentImage() {
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT][20];
        extern IMAGE  imgChomperAttack[9];
        extern IMAGE  imgChomperDigest[6];
        extern int    plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];

        if (state == CHOMPER_ATTACK) {
            int idx = frameIndex;
            if (idx >= 9) idx = 8;
            return &imgChomperAttack[idx];
        }
        if (state == CHOMPER_DIGEST) {
            int idx = frameIndex % 6;
            return &imgChomperDigest[idx];
        }

        // idle
        int count = plantFrames[type] > 0 ? plantFrames[type] : 13;
        int idx   = frameIndex % count;
        IMAGE* img = imgPlant[type][idx];
        return img ? img : Plant::getCurrentImage();
}

void Chomper::getDrawOffset(int& dx, int& dy) {
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT][20];

        IMAGE* idle = imgPlant[type][0];
        IMAGE* cur  = getCurrentImage();
        dx = 0; dy = 0;
        if (idle && cur) {
            int idleW = idle->getwidth();
            int idleH = idle->getheight();
            int curW  = cur->getwidth();
            int curH  = cur->getheight();
            dx = (idleW - curW) / 2;
            dy = (idleH - curH);
        }
}

