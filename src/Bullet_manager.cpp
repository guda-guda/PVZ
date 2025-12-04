#include "Bullet_manager.h"
//重置子弹状态，使所有子弹为未使用状态
void BulletManager::reset() {
    for (auto &b : bullets) {
        b = Bullet();
    }
}
//更新子弹位置和状态
void BulletManager::updateBullets() {
    for (auto &b : bullets) {
        if (!b.used)
            continue;
        b.x += b.speed;
        if (b.x > WIN_WIDTH) {
            b.used = false;
        }
        if (b.blast) {
            b.frameIndex++;
            if (b.frameIndex >= 6) {
                b.used = false;
            }
        }
    }
}
//绘制子弹
void BulletManager::drawBullets() {
    for (auto &b : bullets) {
        if (!b.used)
            continue;

        if (b.blast) {
            int idx = std::min(b.frameIndex, 5);
            putimagePNG(b.x, b.y, &imgBulletBlast[idx]);
        } else {
            putimagePNG(b.x, b.y, &imgBulletNormal);
        }
    }
}
//生成新子弹
void BulletManager::spawnBullet(int row, int startX, int startY, int damage) {
    for (int k = 0; k < MAX_BULLETS; ++k) {
        if (!bullets[k].used) {
            bullets[k].used       = true;
            bullets[k].row        = row;
            bullets[k].x          = startX;
            bullets[k].y          = startY;
            bullets[k].speed      = 6;
            bullets[k].blast      = false;
            bullets[k].frameIndex = 0;
            bullets[k].damage     = damage;
            mciSendStringA("play res/audio/shoop.mp3", NULL, 0, NULL);
            break;
        }
    }
}
