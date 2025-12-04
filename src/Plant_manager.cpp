#include "Plant_manager.h"

PlantManager::PlantManager() {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            plants[r][c] = nullptr;
        }
    }
    for (int i = 0; i < PLANT_COUNT; ++i) {
        plantCost[i] = 0;
    }
    needSunshine[WAN_DOU]                           = 100;
    needSunshine[XIANG_RI_KUI]                      = 50;
    needSunshine[UNATION_PLANT_COUNT + SHI_REN_HUA] = 150;
}

PlantManager::~PlantManager() {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            delete plants[r][c];
            plants[r][c] = nullptr;
        }
    }
}

bool PlantManager::hasPlant(int row, int col) const {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return false;
    }
    return plants[row][col] != nullptr;
}

Plant *PlantManager::getPlant(int row, int col) const {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return nullptr;
    }
    return plants[row][col];
}

bool PlantManager::addPlant(int typeID, int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return false;
    }
    if (plants[row][col] != nullptr) {
        return false; //该位置已有植物
    }
    Plant *newPlant = nullptr;
    switch (typeID) {
    case WAN_DOU:
        newPlant = new Peashooter(row, col);
        break;
    case XIANG_RI_KUI:
        newPlant = new Sunflower(row, col);
        break;
    case UNATION_PLANT_COUNT + SHI_REN_HUA:
        newPlant = new Chomper(row, col);
        break;
    default:
        return false; //未知植物类型
    }
    newPlant->setBulletManager(bulletMgr);
    newPlant->setSunshineManager(sunMgr);
    plants[row][col] = newPlant;
    return true;
}

void PlantManager::removePlant(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    delete plants[row][col];
    plants[row][col] = nullptr;
}

void PlantManager::updatePlants() {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            Plant *p = plants[r][c];
            if (!p) {
                continue;
            }
            p->update();
            p->shoot();
            if (p->isDead) {
                removePlant(r, c);
            }
        }
    }
}

void PlantManager::drawPlants() {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            Plant *p = plants[r][c];
            if (!p) {
                continue;
            }
            IMAGE *img = p->getCurrentImage();
            if (img) {
                int dx = 0, dy = 0;
                p->getDrawOffset(dx, dy);
                putimagePNG(p->x + dx, p->y + dy, img);
            }
        }
    }
}

void PlantManager::reset() {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            delete plants[r][c];
            plants[r][c] = nullptr;
        }
    }
}
