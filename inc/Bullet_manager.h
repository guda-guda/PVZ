#pragma once
#include "plants_gen.h"
#include "Resources.h"
#include "tools.h"
#include <graphics.h>
#include <algorithm>
class BulletManager {
public:
    static const int MAX_BULLETS = 40;
    Bullet bullets[MAX_BULLETS];

    void reset();
    void updateBullets();
    void drawBullets();
    void spawnBullet(int row, int startX, int startY, int damage);
};