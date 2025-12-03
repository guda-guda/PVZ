#pragma once
#include "plant.h"
#include "Resources.h"
#include <graphics.h>

// 植物管理类
class PlantManager{
public:
    //地图棋盘大小
    static const int ROWS = 3;
    static const int COLS = 9;
    
    PlantManager();
    ~PlantManager();
    //查询/访问植物
    bool hasPlant(int row,int col) const;
    Plant* getPlant(int row,int col) const;
    //在指定位置种植植物、移除植物
    bool addPlant(int typeID,int row,int col);
    void removePlant(int row,int col);
    //更新所有植物状态
    void updatePlants();
    //绘制所有植物
    void drawPlants();
private:
    Plant* plants[ROWS][COLS];
};