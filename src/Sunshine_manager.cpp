#include "Sunshine_manager.h"
//重置阳光球状态，使所有阳光球为未使用状态
void SunshineManager::reset() {
    for (auto &b : balls) {
        b = SunshineBall();
    }
}
//找到一个未使用的阳光球槽位并分配
int SunshineManager::allocSlot() {
    for (int i = 0; i < MAX_SUN; ++i) {
        if (!balls[i].used) {
            return i;
        }
    }
    return -1;
}
//天空随机掉落阳光
void SunshineManager::spawnRandomSun() {
    static int count = 0;
    static int fre   = 400;

    ++count;
    if (count < fre)
        return;

    // 重置计时器和下次间隔
    fre   = 200 + rand() % 200;
    count = 0;

    int i = allocSlot();
    if (i < 0)
        return;

    // 重新初始化这个球
    balls[i]            = SunshineBall();
    balls[i].used       = true;
    balls[i].frameIndex = 0;
    balls[i].timer      = 0;
    balls[i].status     = SUNSHINE_DOWN; // 标记为“天空掉落”
    balls[i].t          = 0.0f;
    //横纵随机初始位置
    balls[i].p1   = vector2(300 + rand() % (900 - 300), rand() % 60);
    balls[i].pCur = balls[i].p1;

    balls[i].p4 = vector2((int)balls[i].p1.x, 175 + (rand() % 4) * 90);

    int off        = 2;
    int distance   = (int)(balls[i].p4.y - balls[i].p1.y);
    balls[i].speed = 1.0f / (distance / off);
}
//从植物产生阳光
void SunshineManager::spawnSunFromPlant(int x, int y, int plantH) {
    int i = allocSlot();
    if (i < 0)
        return;

    balls[i]            = SunshineBall();
    balls[i].used       = true;
    balls[i].frameIndex = 0;
    balls[i].timer      = 0;
    balls[i].status     = SUNSHINE_PRODUCT; // 标记为“植物产出”
    balls[i].t          = 0.0f;

    balls[i].p1   = vector2(x, y);
    balls[i].pCur = balls[i].p1;

    // 生成一个左右随机偏移的终点
    int w       = (100 + rand() % 50) * (rand() % 2 ? 1 : -1);
    balls[i].p4 = vector2(x + w, y + plantH);

    // 中间两控制点：简单给个向上拱的形状
    balls[i].p2 = vector2(balls[i].p1.x + w * 0.5f, balls[i].p1.y - 50);
    balls[i].p3 = vector2(balls[i].p1.x + w * 0.7f, balls[i].p1.y - 50);

    // 植物阳光的移动速度可以固定一个小值
    balls[i].speed = 0.02f;
}
//更新阳光球位置
void SunshineManager::updateSuns(int &sunshine) {
    for (auto &b : balls) {
        if (!b.used)
            continue;
        b.frameIndex = (b.frameIndex + 1) % 29;
        if (b.status == SUNSHINE_DOWN) {
            b.t += b.speed;
            b.pCur = b.p1 + b.t * (b.p4 - b.p1);
            if (b.t >= 1) {
                b.status = SUNSHINE_GROUND;
                b.timer  = 0;
            }
        } else if (b.status == SUNSHINE_GROUND) {
            b.timer++;
            if (b.timer >= 100) {
                b.used  = false;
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
                b.timer  = 0;
            }
        }
    }
}
//绘制阳光球
void SunshineManager::drawSuns() {
    for (auto &b : balls) {
        if (!b.used)
            continue;
        putimagePNG((int)b.pCur.x, (int)b.pCur.y, &imgSun[b.frameIndex % 29]);
    }
}
//处理阳光球点击事件
void SunshineManager::handleClick(const ExMessage &msg, int &sunshine) {
    int width = imgSun[0].getwidth(), height = imgSun[0].getheight();
    for (auto &b : balls) {
        if (!b.used)
            continue;
        int x = (int)b.pCur.x, y = (int)b.pCur.y;
        if (msg.x > x && msg.x < x + width && msg.y > y && msg.y < y + height) {
            b.status = SUNSHINE_COLLECT;
            PlaySound(TEXT("res/sunshine.wav"), NULL, SND_FILENAME | SND_ASYNC);
            b.p1           = b.pCur;
            b.p4           = vector2(262, 0);
            b.t            = 0;
            float distance = dis(b.p1 - b.p4);
            float off      = 8;
            b.speed        = 1.0f / (distance / off);
            break;
        }
    }
}