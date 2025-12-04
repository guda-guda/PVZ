#include "Renderer.h"

void Renderer::drawFrame(const GameState &gameState,
                         PlantManager    &plantManager,
                         SunshineManager &sunshineManager,
                         ZombieManager   &zombieManager,
                         BulletManager   &bulletManager) {
    //开始批量绘制
    BeginBatchDraw();
    putimagePNG(-112, 0, &imgBackground);
    putimagePNG(250, 0, &imgBar);
    putimagePNG(150, 12, &imgChanzi);
    //绘制卡片栏以及各类游戏对象
    drawCards();
    plantManager.drawPlants();
    zombieManager.drawZombies();
    sunshineManager.drawSuns();
    bulletManager.drawBullets();
    drawScore(gameState);
    drawPreview(gameState);
    //绘制完成，结束批量绘制
    EndBatchDraw();
}
// 绘制卡片栏
void Renderer::drawCards() {
    for (int i = 0; i < PlantManager::PLANT_COUNT; ++i) {
        int x = 338 + i * 64;
        putimagePNG(x, 6, &imgCards[i]);
    }
}
// 绘制分数（阳光数量）
void Renderer::drawScore(const GameState &gameState) {
    TCHAR scoreText[16];
    _sntprintf(scoreText, 16, _T("%d"), gameState.sunshine);
    outtextxy(278, 67, scoreText);
}
// 获取植物预览图像
IMAGE *getPlantPreview(int type) {
    extern IMAGE *imgPlant[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT][20];
    extern int    plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
    if (type < 0 || type >= UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT)
        return nullptr;
    int count = plantFrames[type] > 0 ? plantFrames[type] : 1;
    for (int i = 0; i < count && i < 20; i++) {
        if (imgPlant[type][i])
            return imgPlant[type][i];
    }
    for (int i = 0; i < 20; i++) {
        if (imgPlant[type][i])
            return imgPlant[type][i];
    }
    return nullptr;
}
// 绘制植物预览图像跟随鼠标以及铲子图标
void Renderer::drawPreview(const GameState &state) {
    if (state.shovelSelected) {
        int dx = imgChanzi.getwidth() / 2;
        int dy = imgChanzi.getheight() / 2;
        putimagePNG(state.mouseX - dx, state.mouseY - dy, &imgChanzi);
        return;
    }
    if (state.curPlantType == -1)
        return;
    IMAGE *img = getPlantPreview(state.curPlantType);
    if (img) {
        int dx = img->getwidth() / 2;
        int dy = img->getheight() / 2;
        putimagePNG(state.mouseX - dx, state.mouseY - dy, img);
    }
}