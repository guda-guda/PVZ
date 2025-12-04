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

    bool quit =false;
    while (!quit) {
        showStartUI();
        RoundResult result = RoundResult::Restart;
        while(result == RoundResult::Restart) {
            result = runOneRound();
        }
        if (result == RoundResult::Exit) {
            quit = true;
        }
    }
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

void Game::resertRoundState(){
    gameState.curPlantType   = -1;
    gameState.sunshine       = 150;
    gameState.killCount      = 0;
    gameState.zmCount        = 0;
    gameState.gameStatus     = GOING;
    gameState.shovelSelected = false;
    gameState.mouseX         = 0;
    gameState.mouseY         = 0;

    plantManager.reset();
    zombieManager.zombies.clear();
    sunshineManager.reset();
    bulletManager.reset();

    loadimage(&imgBackground, TEXT("res/bg.jpg"));
    loadimage(&imgBar, TEXT("res/bar5.png"));
}

Game::RoundResult Game::runOneRound(){
    resertRoundState();
   
    playIntroScene();
    playCardsDrop();
    
    int timer = 0;
    int flag  = true;

    while(true){
        input.handleInput(gameState, plantManager, sunshineManager);

        ExMessage msg;
        if(peekmessage(&msg,EM_KEY)){
            if(msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE){
                return RoundResult::BackToMenu;
            }
        }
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
            if (gameState.gameStatus == WIN || gameState.gameStatus == FAIL) {
                bool win = (gameState.gameStatus == WIN);
                return showGameOverMenu(win);
            }
        }
    }
}

Game::RoundResult Game::showGameOverMenu(bool win){
    if(win){
        loadimage(&imgBackground,TEXT("res/win2.png"));
        mciSendString(TEXT("play res/win.mp3"), NULL, 0, NULL);
    }else{
        loadimage(&imgBackground,TEXT("res/fail2.png"));
        mciSendString(TEXT("play res/lose.mp3"), NULL, 0, NULL);
    }
    mciSendString(TEXT("stop Faster"), NULL, 0, NULL);

    BeginBatchDraw();
    putimage(0, 0, &imgBackground);
    setbkmode(TRANSPARENT);
    settextcolor(BLACK);
    const TCHAR* tip = _T("R - Restart   M - Back to Menu   Esc - Exit Game");
    int          x   = 80;                        
    int          y   = WIN_HEIGHT - 60;
    outtextxy(x, y, tip);
    
    EndBatchDraw();

    ExMessage msg;
    while(true){
        if(peekmessage(&msg,EM_KEY,true)){
            if(msg.message == WM_KEYDOWN){
                if(msg.vkcode == 'R'){
                    return RoundResult::Restart;
                }else if(msg.vkcode == 'M'){
                    return RoundResult::BackToMenu;
                }else if(msg.vkcode == VK_ESCAPE){
                    return RoundResult::Exit;
                }
            }
        }
        Sleep(10);
    }
}