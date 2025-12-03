#pragma once
#include "vector2.h"
#include "plants_gen.h"
#include "Resources.h"
#include "tools.h"
#include <mmsystem.h>

// 前向声明
class Zm;
class BulletManager;
class SunshineManager;

// 植物基类
class Plant {
public:
    int type;
    int x, y;
    int row, col;
    int frameIndex;
    int animTick;
    int blood;
    bool isDead;

protected:
    BulletManager*   bulletMgr;
    SunshineManager* sunMgr;

public:
    Plant(int typeID,int r,int c,int hp);
    virtual ~Plant();

    virtual void update();
    virtual void shoot() {}
    virtual bool interactWithZombie(Zm* zm);
    virtual void takeDamage(int dmg);
    virtual void getDrawOffset(int& dx,int& dy);
    virtual IMAGE* getCurrentImage();

    void setBulletManager(BulletManager* bm)    { bulletMgr = bm; }
    void setSunshineManager(SunshineManager* sm){ sunMgr   = sm; }
};
// 豌豆射手类
class Peashooter : public Plant {
private:
    int shootTimer;
    void createBullet();
public:
    Peashooter(int r, int c);
    void shoot() override;
};
// 向日葵类
class Sunflower : public Plant {
private:
    int sunTimer;
    void createSun();
public:
    Sunflower(int r, int c);
    void update() override;
};
// 大嘴花（食人花 Chomper）
class Chomper : public Plant {
private:
    int state;
    int digestTimer;
    int attackTimer;

public:
    Chomper(int r, int c)
        : Plant(UNATION_PLANT_COUNT + SHI_REN_HUA, r, c, 150),
          state(CHOMPER_IDLE),
          digestTimer(0),
          attackTimer(0) {}

    void update() override {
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

    bool interactWithZombie(Zm* zm) override {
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

    IMAGE* getCurrentImage() override {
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

    void getDrawOffset(int& dx, int& dy) override {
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
};