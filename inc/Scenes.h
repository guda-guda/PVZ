#pragma once
#include "Resources.h"
#include "tools.h"
#include "vector2.h"
#include "Plant_manager.h"
#include <mmsystem.h>
#include <graphics.h>

// 显示开始界面
void showStartUI(){
    IMAGE imgMenu, imgMenu1, imgMenu2;
    loadimage(&imgMenu, TEXT("res/menu.png"));
    loadimage(&imgMenu1, TEXT("res/menu1.png"));
    loadimage(&imgMenu2, TEXT("res/menu2.png"));

    int flag = 0;
    while (1) {
        BeginBatchDraw();
        putimage(0, 0, &imgMenu);
        putimagePNG(474, 75, flag ? &imgMenu2 : &imgMenu1);

        ExMessage msg;
        if (peekmessage(&msg)) {
            if (msg.x >= 475 && msg.x <= 475 + imgMenu1.getwidth()
                && msg.y >= 75 && msg.y <= 75 + imgMenu1.getheight()
                && msg.message == WM_LBUTTONDOWN) {
                flag = 1;
            } else if (msg.message == WM_LBUTTONUP && flag == 1) {
                EndBatchDraw();
                break;
            }
        }
        EndBatchDraw();}
};
// 播放开场动画
void playIntroScene(){
    mciSendString(TEXT("play mySound"), NULL, 0, 0);
    int xMin = WIN_WIDTH - imgBackground.getwidth();
    vector2 points[9] = { {550,80},{530,160},{630,170},{530,200},{525,270},
        {565,370},{605,340},{705,280},{690,340} };
    int index[9];
    for (int i = 0; i < 9; ++i) {
        index[i] = rand() % 11;
    }
    int count = 0;
    for (int x = 0; x >= xMin; x -= 1) {
        BeginBatchDraw();
        putimage(x, 0, &imgBackground);
        ++count;
        for (int k = 0; k < 9; ++k) {
            putimagePNG(points[k].x - xMin + x, points[k].y, &imgZmStand[k][index[k]]);
            if (count >= 4) {
                index[k] = (index[k] + 1) % 11;
            }
        }
        if (count >= 4) count = 0;
        EndBatchDraw();
        Sleep(10);
    }
    for (int x = 0; x < 100; x++) {
        BeginBatchDraw();
        putimage(xMin, 0, &imgBackground);
        ++count;
        for (int k = 0; k < 9; ++k) {
            putimagePNG(points[k].x, points[k].y, &imgZmStand[k][index[k]]);
            if (count >= 4) index[k] = (index[k] + 1) % 11;
        }
        if (count >= 4) count = 0;
        EndBatchDraw();
        Sleep(10);
    }
    for (int x = xMin; x <= -112; x += 1) {
        BeginBatchDraw();
        putimage(x, 0, &imgBackground);
        ++count;
        for (int k = 0; k < 9; ++k) {
            putimagePNG(points[k].x - xMin + x, points[k].y, &imgZmStand[k][index[k]]);
            if (count >= 4) {
                index[k] = (index[k] + 1) % 11;
            }
        }
        if (count >= 4) count = 0;
        EndBatchDraw();
        Sleep(10);
    }
};

// 播放卡片下落动画
void playCardsDrop(){
        int h = imgBar.getheight();
    for (int y = -h; y <= 0; ++y) {
        BeginBatchDraw();
        putimage(-112, 0, &imgBackground);
        putimagePNG(250, y, &imgBar);
        putimagePNG(150, y + 12, &imgChanzi);
        for (int i = 0; i < PlantManager::PLANT_COUNT; ++i) {
            int x = 338 + i * 64;
            putimagePNG(x, y + 6, &imgCards[i]);
        }
        EndBatchDraw();
        Sleep(3);
    }
    Sleep(1000);
    mciSendString(TEXT("stop mySound"), NULL, 0, 0);
    mciSendString(TEXT("play Faster"), NULL, 0, 0);
};