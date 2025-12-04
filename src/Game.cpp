#include "Game.h"

Game::Game() {}

void Game::init() {
    loadAllResources();

    gameState.curPlantType   = -1;
    gameState.sunshine       = 150;
    gameState.killCount      = 0;
    gameState.zmCount        = 0;
    gameState.gameStatus     = GOING;
    gameState.shovelSelected = false;
    gameState.mouseX         = 0;
    gameState.mouseY         = 0;

    //打开音乐
    mciSendString(TEXT("open res/audio/Look_up_at_the_Sky.mp3 alias mySound"), NULL, 0, 0);
    mciSendString(TEXT("open res/audio/Faster.mp3 alias Faster"), NULL, 0, 0);

    plantManager.setManagers(&bulletManager, &sunshineManager);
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
}

void Game::run() {
    init();

    //开场场景
    showStartUI();
    playIntroScene();
    playCardsDrop();

    int  timer = 0;
    bool flag  = true;

    while (true) {
        input.handleInput(gameState, plantManager, sunshineManager);
        //简单的定时器实现固定帧率
        timer += getDelay();
        if (timer > 16) {
            //大约60FPS
            flag  = true;
            timer = 0;
        }
        if (flag) {
            flag = false;
            update();
            renderer.drawFrame(gameState, plantManager, sunshineManager, zombieManager, bulletManager);
            if (checkGameOver()) {
                break;
            }
        }
    }
    putimage(0, 0, &imgBackground);
    system("pause");
}

void Game::collisionCheck() {
    zombieManager.checkCollisionWithBullets(bulletManager.bullets, BulletManager::MAX_BULLETS);
    zombieManager.checkCollisionWithPlants(plantManager);
}

void Game::update() {
    sunshineManager.spawnRandomSun();
    sunshineManager.updateSuns(gameState.sunshine);
    plantManager.updatePlants();
    zombieManager.spawnZombies(gameState, gameState.killCount);
    zombieManager.updateZombies(gameState, gameState.killCount);
    bulletManager.updateBullets();
    collisionCheck();
}

bool Game::checkGameOver() {
    if (gameState.gameStatus == WIN) {
        Sleep(2000);
        loadimage(&imgBackground, TEXT("res/win2.png"));
        mciSendString(TEXT("play res/win.mp3"), NULL, 0, 0);
        mciSendString(TEXT("stop Faster"), NULL, 0, 0);
        return true;
    } else if (gameState.gameStatus == FAIL) {
        Sleep(2000);
        loadimage(&imgBackground, TEXT("res/fail2.png"));
        mciSendString(TEXT("play res/lose.mp3"), NULL, 0, 0);
        mciSendString(TEXT("stop Faster"), NULL, 0, 0);
        return true;
    }
    return false;
}