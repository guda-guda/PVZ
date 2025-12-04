#pragma once
#include "Resources.h"
#include "plant.h"

#include <graphics.h>
#include <map>

class BulletManager;
class SunshineManager;

// 植物管理类
class PlantManager {
  public:
    //地图棋盘大小
    static const int   ROWS        = 3;
    static const int   COLS        = 9;
    static const int   PLANT_COUNT = UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT;
    int                plantCost[PLANT_COUNT];
    std::map<int, int> needSunshine;  //植物类型对应的阳光需求
    BulletManager     *bulletMgr;
    SunshineManager   *sunMgr;

    PlantManager();
    ~PlantManager();
    //查询/访问植物
    bool   hasPlant(int row, int col) const;
    Plant *getPlant(int row, int col) const;
    //在指定位置种植植物、移除植物
    bool addPlant(int typeID, int row, int col);
    void removePlant(int row, int col);
    //更新所有植物状态
    void updatePlants();
    //绘制所有植物
    void drawPlants();
    void setManagers(BulletManager *bm, SunshineManager *sm) {
        bulletMgr = bm;
        sunMgr    = sm;
    };
    void reset();
  private:
    Plant *plants[ROWS][COLS];
};