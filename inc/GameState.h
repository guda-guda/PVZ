#pragma once

enum { GOING, WIN, FAIL };

struct GameState {
    int  sunshine       = 150;
    bool shovelSelected = false;
    int  mouseX         = 0;
    int  mouseY         = 0;
    int  curPlantType   = -1; //选中的植物类型
    int  killCount      = 0;
    int  zmCount        = 0;
    int  gameStatus     = GOING;
};
