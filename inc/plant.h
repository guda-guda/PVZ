#pragma once
#include "vector2.h"
#include "plants_gen.h"
#include "Resources.h"
#include "tools.h"
#include <mmsystem.h>

#include "Zomby.h"


// 植物基类
class Plant {
public:
    int type;
    int x,y;
    int row,col;
    int frameIndex;
    int animTick;
    int blood;
    bool isDead;

    Plant(int typeID,int r,int c,int hp):type(typeID),row(r),col(c),frameIndex(0),animTick(0),blood(hp),
                             isDead(false)
    {       
        x = 250 - 112 + c * 82.5;
        y = 175 + r * 105 + 10;
    }
    
    virtual ~Plant() {};
    virtual void update(){
        animTick++;
        if(animTick % 3 == 0){
            frameIndex++;
        }
    }
    virtual void shoot(){}
    virtual bool interactWithZombie(Zm* zm){
        return false;
    }
    virtual void takeDamage(int dmg){
        blood -= dmg;
        if(blood <= 0){
            isDead = true;
        }
    }
    virtual void getDrawOffset(int& dx,int& dy){
        dx = 0; dy = 0;
    }
    virtual IMAGE* getCurrentImage(){
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
        extern int plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
        IMAGE* img = nullptr;
        int count = plantFrames[type] > 0 ? plantFrames[type] : 20;
        int idx = frameIndex % count;
        img = imgPlant[type][idx];
        if(!img){
            for(int k = idx; k >= 0 && !img; --k){
                img = imgPlant[type][k];
            }
        }
        if(!img){
            for(int k = 0; k < 20 && !img; ++k){
                img = imgPlant[type][k];
            }
        }
        return img;
    }
};

class Peashooter : public Plant {
    private:
    int shootTimer;
    public:
    Peashooter(int r, int c): Plant(WAN_DOU, r, c, 100){
        shootTimer = 0;
    }

    void createBullet(){
        extern Bullet bullets[40];
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];

        int bulletMax = 40;
        int k;
        for(k = 0; k < bulletMax && bullets[k].used; ++k);
        if(k < bulletMax){
            bullets[k].used = true;
            bullets[k].row = this->row;
            bullets[k].speed = 6;

            int plantW = imgPlant[WAN_DOU][0]->getwidth();
            bullets[k].x = this->x + plantW - 10;
            bullets[k].y = this->y + 5;

            bullets[k].blast = false;
            bullets[k].frameIndex = 0;
            bullets[k].damage = 10;
            mciSendStringA("play res/audio/shoop.mp3", NULL, 0, NULL);
        }
}

    void shoot() override {
        shootTimer++;
        if(shootTimer > 120){
            shootTimer = 0;
            createBullet();
        }
    }
};

class Sunflower : public Plant {
    private:
    int sunTimer;
    public:
    Sunflower(int r, int c):Plant(XIANG_RI_KUI, r, c, 80){
        sunTimer = 0;
    }

    void createSun(){
        extern SunshineBall balls[10];
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];

        int ballMax = 10;
        int k;
        for(k = 0; k < ballMax && balls[k].used; ++k);
        if(k < ballMax){
            balls[k].used = true;
            balls[k].p1 = vector2(this->x, this->y);
            //抛物线终点计算
            int w = (100 + rand() % 50) * (rand() % 2 ? 1 : -1);
            int plantH = imgPlant[XIANG_RI_KUI][0]->getheight();

            balls[k].p4 = vector2(this->x + w, this->y + plantH);
            balls[k].p2 = vector2(balls[k].p1.x + w * 0.5, balls[k].p1.y - 50);
            balls[k].p3 = vector2(balls[k].p1.x + w * 0.7, balls[k].p1.y - 50);
            
            balls[k].status = SUNSHINE_PRODUCT;
            balls[k].speed = 0.02;
            balls[k].t = 0;
        }
    }

    void update() override{
        Plant::update();
        sunTimer++;
        if(sunTimer > 300){
            sunTimer = 0;
            createSun();
        }
    }
};

class Chomper : public Plant{
    private:
    int state;
    int digestTimer;
    int attackTimer;
    public:
    Chomper(int r, int c):Plant(UNATION_PLANT_COUNT+SHI_REN_HUA, r, c, 150){
        state = CHOMPER_IDLE;
        digestTimer = 0;
        attackTimer = 0;
    }

    void update() override{
        ++animTick;
        if(state == CHOMPER_ATTACK){
            if(animTick % 4 == 0){
                ++frameIndex;
            }
            if(frameIndex >= 8){
                state = CHOMPER_DIGEST;
                frameIndex = 0;
                digestTimer = 0;
                animTick = 0;
            }
            return;
        }
        if(state == CHOMPER_DIGEST){
            if(animTick % 5 == 0){
                frameIndex = (frameIndex + 1) % 6;
            }
            ++digestTimer;
            if(digestTimer > 1000){
                digestTimer = 0;
                state = CHOMPER_IDLE;
                frameIndex = 0;
                animTick = 0;
            }
            return;
        }
        if(animTick % 4 == 0){
            frameIndex = (frameIndex + 1) % 13;
        }
    }

    bool interactWithZombie(Zm* zm) override{
        if(state != CHOMPER_IDLE){
            return false;
        }
        int dist = zm->x - (this->x + 20); // anchor near mouth
        if(dist > -40 && dist < 90){
            mciSendStringA("play res/chomper_bite.mp3", NULL, 0, NULL);

            zm->blood = 0;
            zm->isDead = true;
            zm->isEating = false;
            zm->frameIndex = 0;   // avoid bullet-death animation when chomped
            zm->animTick = 0;

            state = CHOMPER_ATTACK;
            frameIndex = 0;
            animTick = 0;
            digestTimer = 0;

            return true;
        }
        return false;
    }
    IMAGE* getCurrentImage() override{
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
        extern IMAGE imgChomperAttack[9];
        extern IMAGE imgChomperDigest[6];
        if(state == CHOMPER_ATTACK){
            int idx = frameIndex;
            if(idx >= 9) idx = 8;
            return &imgChomperAttack[idx];
        }
        if(state == CHOMPER_DIGEST){
            int idx = frameIndex % 6;
            return &imgChomperDigest[idx];
        }
        // idle
        extern int plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
        int count = plantFrames[type] > 0 ? plantFrames[type] : 13;
        int idx = frameIndex % count;
        IMAGE* img = imgPlant[type][idx];
        return img ? img : Plant::getCurrentImage();
    }
    void getDrawOffset(int& dx,int& dy) override{
        extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
        IMAGE* idle = imgPlant[type][0];
        IMAGE* cur = getCurrentImage();
        dx = 0; dy = 0;
        if(idle && cur){
            int idleW = idle->getwidth();
            int idleH = idle->getheight();
            int curW = cur->getwidth();
            int curH = cur->getheight();
            dx = (idleW - curW) / 2;
            dy = (idleH - curH);
        }
    }
};
