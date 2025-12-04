#pragma once
#include "Resources.h"
#include "plants_gen.h"
#include "tools.h"
#include "vector2.h"

#include <mmsystem.h>

// 前向声明
class Zm;
class BulletManager;
class SunshineManager;

// 植物基类
class Plant {
  public:
    int  type;
    int  x, y;
    int  row, col;
    int  frameIndex;
    int  animTick;
    int  blood;
    bool isDead;

  protected:
    BulletManager   *bulletMgr;
    SunshineManager *sunMgr;

  public:
    Plant(int typeID, int r, int c, int hp);
    virtual ~Plant();

    virtual void   update();
    virtual void   shoot() {}
    virtual bool   interactWithZombie(Zm *zm);
    virtual void   takeDamage(int dmg);
    virtual void   getDrawOffset(int &dx, int &dy);
    virtual IMAGE *getCurrentImage();

    void setBulletManager(BulletManager *bm) {
        bulletMgr = bm;
    }
    void setSunshineManager(SunshineManager *sm) {
        sunMgr = sm;
    }
};
// 豌豆射手类
class Peashooter : public Plant {
  private:
    int  shootTimer;
    void createBullet();

  public:
    Peashooter(int r, int c);
    void shoot() override;
};
// 向日葵类
class Sunflower : public Plant {
  private:
    int  sunTimer;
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
        : Plant(UNATION_PLANT_COUNT + SHI_REN_HUA, r, c, 150), state(CHOMPER_IDLE), digestTimer(0), attackTimer(0) {}
    void   update() override;
    bool   interactWithZombie(Zm *zm) override;
    IMAGE *getCurrentImage() override;
    void   getDrawOffset(int &dx, int &dy) override;
};