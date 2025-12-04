#include "InputController.h"

#include "Resources.h"

#include <mmsystem.h>

void InputController::handleInput(GameState &gameState, PlantManager &plantManager, SunshineManager &sunshineManager) {
    ExMessage  msg;
    static int dragStatus = 0;

    if (!peekmessage(&msg)) {
        return;
    }

    if (msg.message == WM_LBUTTONDOWN) {
        //点击卡片区域：选择某个植物
        if (msg.x > 338 && msg.x < 338 + 64 * (PlantManager::PLANT_COUNT) && msg.y >= 6 && msg.y <= 96) {
            int index  = (msg.x - 338) / 64;
            dragStatus = 1;

            int type = -1;
            if (index == 0)
                type = WAN_DOU;
            else if (index == 1)
                type = XIANG_RI_KUI;
            else if (index == 2)
                type = UNATION_PLANT_COUNT + SHI_REN_HUA;

            if (type != -1 && gameState.sunshine >= plantManager.needSunshine[type]) {
                gameState.curPlantType = type;
            }
            if (gameState.shovelSelected) {
                gameState.shovelSelected = false;
            }
        }
        //点击铲子图标：切换铲子状态
        else if (msg.x > 150 && msg.x < 230 && msg.y > 12 && msg.y < 92) {
            gameState.shovelSelected = !gameState.shovelSelected;
            if (gameState.shovelSelected) {
                gameState.curPlantType = -1;
            }
        }
        //其他区域：铲植物或者收集阳光
        else {
            if (gameState.shovelSelected) {
                //铲植物
                if (msg.x >= 250 - 112 && msg.x <= 990 - 112 && msg.y >= 175 && msg.y <= 490) {
                    int    row = (msg.y - 175) / 105;
                    int    col = (msg.x - 250 + 112) / 82.5;
                    Plant *p   = plantManager.getPlant(row, col);
                    if (p) {
                        PlaySound(TEXT("res/plant.wav"), NULL, SND_FILENAME | SND_ASYNC);
                        //返还一半阳光
                        gameState.sunshine += plantManager.needSunshine[p->type] / 2;
                        plantManager.removePlant(row, col);
                    }
                }
            }
            //收集阳光
            else {
                sunshineManager.handleClick(msg, gameState.sunshine);
            }
        }
    } else if ((msg.message == WM_MOUSEMOVE && dragStatus == 1) || gameState.shovelSelected) {
        //更新鼠标位置
        gameState.mouseX = msg.x;
        gameState.mouseY = msg.y;
    } else if (msg.message == WM_LBUTTONUP) {
        //放置植物
        if (msg.x >= 250 - 112 && msg.x <= 990 - 112 && msg.y >= 175 && msg.y <= 490) {
            int row = (msg.y - 175) / 105;
            int col = (msg.x - 250 + 112) / 82.5;
            if (!plantManager.hasPlant(row, col) && gameState.curPlantType >= 0) {
                if (plantManager.addPlant(gameState.curPlantType, row, col)) {
                    PlaySound(TEXT("res/plant.wav"), NULL, SND_FILENAME | SND_ASYNC);
                    gameState.sunshine -= plantManager.needSunshine[gameState.curPlantType];
                }
            }
        }
        dragStatus             = 0;
        gameState.curPlantType = -1;
    }
}