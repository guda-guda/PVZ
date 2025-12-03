#include "Sunshine_manager.h"
//重置阳光球状态，使所有阳光球为未使用状态
void SunshineManager::reset() {
    for (auto& b : balls) {
        b = SunshineBall();
    }
}
//生成随机阳光球
void SunshineManager::spawnRandomSun() {
    static int count = 0;
    static int fre = 400;
    ++count;
    if (count >= fre) {
        fre = 200 + rand() % 200;
        count = 0;
        int i = 0;
        for (; i < 10 && balls[i].used; ++i);
        if (i >= 10) return;
        balls[i] = SunshineBall();
        balls[i].used = true;
        balls[i].frameIndex = 0;
        balls[i].timer = 0;
        balls[i].status = SUNSHINE_DOWN;
        balls[i].t = 0;
        balls[i].p1 = vector2(300 + rand() % (900 - 300), rand() % 60);
        balls[i].pCur = balls[i].p1;
        balls[i].p4 = vector2((int)balls[i].p1.x, 175 + (rand() % 4) * 90);
        int off = 2;
        int distance = (int)(balls[i].p4.y - balls[i].p1.y);
        balls[i].speed = 1.0f / (distance / off);
    }
}
//更新阳光球位置
void SunshineManager::updateSuns(int& sunshine) {
    for (auto& b : balls) {
        if (!b.used) continue;
        b.frameIndex = (b.frameIndex + 1) % 29;
        if (b.status == SUNSHINE_DOWN) {
            b.t += b.speed;
            b.pCur = b.p1 + b.t * (b.p4 - b.p1);
            if (b.t >= 1) {
                b.status = SUNSHINE_GROUND;
                b.timer = 0;
            }
        } else if (b.status == SUNSHINE_GROUND) {
            b.timer++;
            if (b.timer >= 100) {
                b.used = false;
                b.timer = 0;
            }
        } else if (b.status == SUNSHINE_COLLECT) {
            b.t += b.speed;
            b.pCur = b.p1 + b.t * (b.p4 - b.p1);
            if (b.t > 1) {
                b.used = false;
                sunshine += 25;
            }
        } else if (b.status == SUNSHINE_PRODUCT) {
            b.t += b.speed;
            b.pCur = calcBezierPoint(b.t, b.p1, b.p2, b.p3, b.p4);
            if (b.t > 1) {
                b.status = SUNSHINE_GROUND;
                b.timer = 0;
            }
        }
    }
}
//绘制阳光球
void SunshineManager::drawSuns() {
    for (auto& b : balls) {
        if (!b.used) continue;
        putimagePNG((int)b.pCur.x, (int)b.pCur.y, &imgSun[b.frameIndex % 29]);
    }
}
//处理阳光球点击事件
void SunshineManager::handleClick(const ExMessage& msg,int& sunshine) {
    int width = imgSun[0].getwidth(), height = imgSun[0].getheight();
    for (auto& b : balls) {
        if (!b.used) continue;
        int x = (int)b.pCur.x, y = (int)b.pCur.y;
        if (msg.x > x && msg.x < x + width && msg.y > y && msg.y < y + height) {
            b.status = SUNSHINE_COLLECT;
            PlaySound(TEXT("res/sunshine.wav"), NULL, SND_FILENAME | SND_ASYNC);
            b.p1 = b.pCur;
            b.p4 = vector2(262, 0);
            b.t = 0;
            float distance = dis(b.p1 - b.p4);
            float off = 8;
            b.speed = 1.0f / (distance / off);
            break;
        }
    }
}