// game core
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <graphics.h>
#include <time.h>
#include <mmsystem.h>
#include <map>
#include <string>
#include <tchar.h>
#include "tools.h"
#include "Resources.h"
#include "Plant_manager.h"
#include "Zomby_manager.h"
#include "vector2.h"

using namespace std;

enum { GOING, WIN, FAIL };
constexpr int PLANT_COUNT = UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT;

struct GameState {
    int sunshine = 150;
    bool shovelSelected = false;
    int mouseX = 0;
    int mouseY = 0;
    int curPlantType;
};
GameState gameState;
map<int, int> needSunshine;

int killCount;
int zmCount;
int gameStatus;
bool isSelected;
int sunshine;

int curX, curY;
int curPlant; // 当前选中的植物类型（0 起）
SunshineBall balls[10];
Bullet bullets[40];

PlantManager plantManager;
ZombieManager zombieManager;

void drawCards() {
    for (int i = 0; i < PLANT_COUNT; ++i) {
        int x = 338 + i * 64;
        putimagePNG(x, 6, &imgCards[i]);
    }
}
void drawScore() {
    TCHAR scoreText[16];
    _stprintf_s(scoreText, _T("%d"), sunshine);
    outtextxy(278, 67, scoreText);
}

void drawChanzi() {
    if (isSelected) {
        putimagePNG(curX - imgChanzi.getheight() / 2, curY - imgChanzi.getheight() / 2, &imgChanzi);
    }
}

IMAGE* getPlantPreview(int type){
    extern IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
    extern int plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
    if(type < 0 || type >= UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT) return nullptr;
    int count = plantFrames[type] > 0 ? plantFrames[type] : 1;
    for(int i = 0;i < count && i < 20;i++){
        if(imgPlant[type][i]) return imgPlant[type][i];
    }
    for(int i = 0;i < 20;i++){
        if(imgPlant[type][i]) return imgPlant[type][i];
    }
    return nullptr;
}

void drawPlantPreview(){
    if(curPlant < 0 || isSelected) return;
    IMAGE* img = getPlantPreview(curPlant);
    if(!img) return;
    int w = img->getwidth();
    int h = img->getheight();
    putimagePNG(curX - w/2, curY - h/2, img);
}

void drawSunshine() {
    for (auto& b : balls) {
        if (!b.used) continue;
        putimagePNG((int)b.pCur.x, (int)b.pCur.y, &imgSun[b.frameIndex % 29]);
    }
}

void drawBullet() {
    for (auto& b : bullets) {
        if (!b.used) continue;
        if (b.blast) {
            putimagePNG(b.x, b.y, &imgBulletBlast[min(b.frameIndex, 5)]);
        } else {
            putimagePNG(b.x, b.y, &imgBulletNormal);
        }
    }
}

void updateWindow() {
    BeginBatchDraw();
    putimagePNG(-112, 0, &imgBackground);
    putimagePNG(250, 0, &imgBar);
    putimagePNG(150, 12, &imgChanzi);
    drawCards();
    plantManager.drawPlants();
    zombieManager.drawZombies();
    drawSunshine();
    drawBullet();
    drawScore();
    drawChanzi();
    drawPlantPreview();
    EndBatchDraw();
}

void collectSunshine(ExMessage* msg) {
    int width = imgSun[0].getwidth(), height = imgSun[0].getheight();
    for (auto& b : balls) {
        if (!b.used) continue;
        int x = (int)b.pCur.x, y = (int)b.pCur.y;
        if (msg->x > x && msg->x < x + width && msg->y > y && msg->y < y + height) {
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

void userClick() {
    ExMessage msg;
    static int status = 0;
    if (peekmessage(&msg)) {
        if (msg.message == WM_LBUTTONDOWN) {
            if (msg.x > 338 && msg.x < 338 + 64 * PLANT_COUNT && msg.y >= 6 && msg.y <= 96) {
                int index = (msg.x - 338) / 64;
                status = 1;
                if (sunshine >= needSunshine[index]) curPlant = index;
                if (isSelected) isSelected = false;
            } else if (msg.x > 150 && msg.x < 230 && msg.y > 12 && msg.y < 92) {
                isSelected = !isSelected;
            } else {
                if (isSelected) {
                    if (msg.x >= 250 - 112 && msg.x <= 990 - 112 && msg.y >= 175 && msg.y <= 490) {
                        int row = (msg.y - 175) / 105;
                        int col = (msg.x - 250 + 112) / 82.5;
                        Plant* p = plantManager.getPlant(row, col);
                        if (p) {
                            PlaySound(TEXT("res/plant.wav"), NULL, SND_FILENAME | SND_ASYNC);
                            sunshine += needSunshine[p->type] / 2;
                            plantManager.removePlant(row, col);
                        }
                    }
                } else {
                    collectSunshine(&msg);
                }
            }
        } else if ((msg.message == WM_MOUSEMOVE && status == 1) || isSelected) {
            curX = msg.x;
            curY = msg.y;
        } else if (msg.message == WM_LBUTTONUP) {
            if (msg.x >= 250 - 112 && msg.x <= 990 - 112 && msg.y >= 175 && msg.y <= 490) {
                int row = (msg.y - 175) / 105;
                int col = (msg.x - 250 + 112) / 82.5;
                if (!plantManager.hasPlant(row, col) && curPlant >= 0) {
                    if (plantManager.addPlant(curPlant, row, col)) {
                        PlaySound(TEXT("res/plant.wav"), NULL, SND_FILENAME | SND_ASYNC);
                        sunshine -= needSunshine[curPlant];
                    }
                }
            }
            status = 0;
            curPlant = -1;
        }
    }
}

void createSunshine() {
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

void updateSunshine() {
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

void updateBullet() {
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

void collisionCheck() {
    zombieManager.checkCollisionWithBullets(bullets, 40);
    zombieManager.checkCollisionWithPlants(plantManager);
}

void updateGame() {
    createSunshine();
    updateSunshine();
    plantManager.updatePlants();
    zombieManager.spawnZombies();
    zombieManager.updateZombies();
    updateBullet();
    collisionCheck();
}

void startUI() {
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
        EndBatchDraw();
    }
}

void viewScene() {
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
}

void CardsDown() {
    int h = imgBar.getheight();
    for (int y = -h; y <= 0; ++y) {
        BeginBatchDraw();
        putimage(-112, 0, &imgBackground);
        putimagePNG(250, y, &imgBar);
        putimagePNG(150, y + 12, &imgChanzi);
        for (int i = 0; i < PLANT_COUNT; ++i) {
            int x = 338 + i * 64;
            putimagePNG(x, y + 6, &imgCards[i]);
        }
        EndBatchDraw();
        Sleep(3);
    }
    Sleep(1000);
    mciSendString(TEXT("stop mySound"), NULL, 0, 0);
    mciSendString(TEXT("play Faster"), NULL, 0, 0);
}

bool checkOver() {
    bool res = false;
    if (gameStatus == WIN) {
        Sleep(2000);
        loadimage(&imgBackground, TEXT("res/win2.png"));
        mciSendString(TEXT("play res/win.mp3"), NULL, 0, 0);
        mciSendString(TEXT("stop Faster"), NULL, 0, 0);
        res = true;
    } else if (gameStatus == FAIL) {
        Sleep(2000);
        loadimage(&imgBackground, TEXT("res/fail2.png"));
        mciSendString(TEXT("play res/lose.mp3"), NULL, 0, 0);
        mciSendString(TEXT("stop Faster"), NULL, 0, 0);
        res = true;
    }
    return res;
}

void gameInit() {
    loadAllResources();

    for (auto& b : balls) b = SunshineBall();
    for (auto& b : bullets) b = Bullet();

    curPlant = -1;
    sunshine = 150;
    killCount = 0;
    zmCount = 0;
    gameStatus = GOING;
    isSelected = false;

    needSunshine[WAN_DOU] = 100;
    needSunshine[XIANG_RI_KUI] = 50;
    needSunshine[UNATION_PLANT_COUNT + SHI_REN_HUA] = 150;

    mciSendString(TEXT("open res/audio/Look_up_at_the_Sky.mp3 alias mySound"), NULL, 0, 0);
    mciSendString(TEXT("open res/audio/Faster.mp3 alias Faster"), NULL, 0, 0);

    srand((unsigned)time(NULL));
    initgraph(WIN_WIDTH, WIN_HEIGHT, 1);
    LOGFONT f;
    gettextstyle(&f);
    f.lfHeight = 30;
    f.lfWeight = 15;
    _tcscpy_s(f.lfFaceName, LF_FACESIZE, TEXT("Segoe UI Black"));
    f.lfQuality = ANTIALIASED_QUALITY;
    settextstyle(&f);
    setbkmode(TRANSPARENT);
    setcolor(BLACK);
    setcolor(BLACK);
}

int main() {
    gameInit();
    startUI();
    viewScene();
    CardsDown();
    int timer = 0;
    bool flag = true;

    while (1) {
        userClick();
        timer += getDelay();
        if (timer > 16) {
            flag = true;
            timer = 0;
        }
        if (flag) {
            flag = false;
            updateWindow();
            updateGame();
            if (checkOver()) {
                break;
            }
        }
    }
    putimage(0, 0, &imgBackground);
    system("pause");
    return 0;
}
