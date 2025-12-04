#pragma once
#include "plants_gen.h"
#include "vector2.h"
#include "Resources.h"
#include "tools.h"
#include <graphics.h>

class SunshineManager {
public:
    static const int MAX_SUN = 10;
    SunshineBall balls[MAX_SUN];

    void reset();
    int allocSlot();
    void spawnSunFromPlant(int x, int y, int plantH);
    void spawnRandomSun();
    void updateSuns(int& sunshine);
    void drawSuns();
    void handleClick(const ExMessage& msg,int& sunshine);
};
