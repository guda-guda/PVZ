#pragma once
#include "vector2.h"

// 子弹类
class Bullet {
  public:
    int  x, y, row;
    bool used;
    int  speed;
    bool blast;
    int  frameIndex;
    int  damage;

    Bullet() : x(0), y(0), row(0), used(false), speed(0), blast(false), frameIndex(0), damage(0) {}
};

// 阳光球类
class SunshineBall {
  public:
    int     x, y;
    int     frameIndex;
    int     endy;
    bool    used;
    int     timer;
    float   xoff, yoff;
    float   t;
    vector2 p1, p2, p3, p4;
    vector2 pCur;
    float   speed;
    int     status;

    SunshineBall()
        : x(0), y(0), frameIndex(0), endy(0), used(false), timer(0), xoff(0), yoff(0), t(0), speed(0), status(0) {}
};