#include "Bullet_manager.h"
//重置子弹状态，使所有子弹为未使用状态
void BulletManager::reset() {
    for (auto& b : bullets) {
        b = Bullet();
    }
}
//更新子弹位置和状态
void BulletManager::updateBullets() {
    for (auto& b : bullets) {
        if (!b.used) continue;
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
    for (auto& b : bullets) {
        if (b.blast) {
            putimage(b.x, b.y, &imgBulletBlast[std::min(b.frameIndex, 5)]);
        } else {
            putimage(b.x, b.y, &imgBulletNormal);
        }
        }
}
