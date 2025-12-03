#pragma once
#include "plants_gen.h"
#include "Plant_manager.h"
#include <graphics.h>

class SunshineManager {
public:
    static const int MAX_SUN = 10;
    SunshineBall balls[MAX_SUN];

    void reset();
    void spawnRandomSun();
    void updateSuns(int& sunshine);
    void drawSuns();
    void handleClick(const ExMessage& msg,int& sunshine);
};
