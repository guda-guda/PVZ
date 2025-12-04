#pragma once
#include "Resources.h"
#include "vector2.h"

#define ZM_MAX 30

// Zombie base class
class Zm {
  public:
    int   type;
    int   x, y, row;
    float floatX;
    int   frameIndex;
    int   blood;
    int   maxBlood;
    float speed;
    int   damage;
    int   animTick;

    bool isDead;
    bool isEating;
    bool toDelete;

    Zm(int r, int t, int hp, float spd, int dmg)
        : type(t), x(WIN_WIDTH), y(125 + r * 100), row(r), floatX((float)WIN_WIDTH), frameIndex(0), blood(hp),
          maxBlood(hp), speed(spd), damage(dmg), animTick(0), isDead(false), isEating(false), toDelete(false) {}

    virtual ~Zm() {}
    virtual void update() {
        ++animTick;
        if (isDead) {
            if (animTick % 3 == 0) {
                ++frameIndex;
            }
            if (frameIndex >= 20) {
                toDelete = true;
            }
        } else if (isEating) {
            if (animTick % 3 == 0) {
                frameIndex = (frameIndex + 1) % 21;
            }
        } else {
            floatX -= speed;
            x = (int)floatX; // sync float pos to int for rendering
            if (animTick % 3 == 0) {
                frameIndex = (frameIndex + 1) % 22;
            }
        }
    }
    virtual void takeDamage(int dmg) {
        blood -= dmg;
        if (blood <= 0) {
            isDead     = true;
            isEating   = false;
            speed      = 0;
            frameIndex = 0;
            animTick   = 0;
        }
    }
};

// Normal zombie
class NormalZm : public Zm {
  public:
    NormalZm(int r) : Zm(r, ZM_NORMAL, 100, 0.35f, 3) {}
};
// Conehead zombie
class ConeHeadZm : public Zm {
  public:
    ConeHeadZm(int r) : Zm(r, ZM_CONEHEAD, 150, 0.3f, 3) {}
};
// Buckethead zombie
class BucketZm : public Zm {
  public:
    BucketZm(int r) : Zm(r, ZM_BUCKET, 300, 0.25f, 3) {}
};
