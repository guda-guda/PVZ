#pragma once
#include "Resources.h"
#include "plants_gen.h"
#include "tools.h"

#include <algorithm>
#include <graphics.h>
class BulletManager {
  public:
    static const int MAX_BULLETS = 40;
    Bullet           bullets[MAX_BULLETS];

    void reset();
    void updateBullets();
    void drawBullets();
    void spawnBullet(int row, int startX, int startY, int damage);
};