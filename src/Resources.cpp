#include "../inc/Resources.h"
#include <stdio.h>
#include <filesystem>

namespace fs = std::filesystem;

IMAGE imgBackground;
IMAGE imgBar;
IMAGE imgCards[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
IMAGE* imgPlant[UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT][20];
IMAGE imgSun[29];
IMAGE imgChanzi;
IMAGE imgChomperAttack[9];
IMAGE imgChomperDigest[6];

IMAGE imgZM[ZM_COUNT][22];
IMAGE imgZmDead[ZM_COUNT][20];
IMAGE imgZmEat[ZM_COUNT][21];
IMAGE imgZmStand[ZM_COUNT][11];
int zmWalkFrames[ZM_COUNT]  = {22,22,22};
int zmDeadFrames[ZM_COUNT]  = {20,20,20};
int zmEatFrames[ZM_COUNT]   = {21,21,21};
int zmStandFrames[ZM_COUNT] = {11,11,11};

IMAGE imgBulletNormal;
IMAGE imgBulletBlast[6];
int plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT] = {0};

//检查文件是否存在
static bool fileExist(const TCHAR* name) { 
    try{
        return fs::exists(fs::path(name));
    }catch(...){
        return false;
    }
}

void loadAllResources(){
    // 背景和工具栏
    loadimage(&imgBackground, _T("res/bg.jpg"));
    loadimage(&imgBar, _T("res/bar5.png"));

    // 初始化植物指针数组
    for(int i = 0;i<UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT;i++){
        for(int j = 0;j<20;j++){
            imgPlant[i][j] = nullptr;
        }
    }

    // 卡片
    TCHAR name[128];
    for(int i = 0;i<UNATION_PLANT_COUNT+ACTIONABLE_PLANT_COUNT;i++){
        _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/Cards/card_%d.png"), i+1);
        loadimage(&imgCards[i], name);
    }

    // 普通植物
    for(int i = 0;i<UNATION_PLANT_COUNT;i++){
        int count = 0;
        for(int j = 0;j<20;j++){
            _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/zhiwu/%d/%d.png"), i, j+1);
            if(fileExist(name)){
                imgPlant[i][j] = new IMAGE;
                loadimage(imgPlant[i][j], name);
                ++count;
            }else{
                break;
            }
        }
        plantFrames[i] = count > 0 ? count : 20;
    }

    // 食人花：待机、攻击、消化
    int chomperCount = 0;
    for(int j = 0;j<13;j++){
        _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/zhiwu/2/%d.png"), j+1);
        if(fileExist(name)){
            imgPlant[SHI_REN_HUA + UNATION_PLANT_COUNT][j] = new IMAGE;
            loadimage(imgPlant[SHI_REN_HUA + UNATION_PLANT_COUNT][j], name);
            ++chomperCount;
        }else{
            break;
        }
    }
    plantFrames[SHI_REN_HUA + UNATION_PLANT_COUNT] = chomperCount > 0 ? chomperCount : 13;
    for(int j = 0;j<9;j++){
        _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/zhiwu/2/attack/attack (%d).png"), j+1);
        if(fileExist(name)){
            loadimage(&imgChomperAttack[j], name);
        }else{
            break;
        }
    }
    for(int j = 0;j<6;j++){
        _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/zhiwu/2/digest/digest (%d).png"), j+1);
        if(fileExist(name)){
            loadimage(&imgChomperDigest[j], name);
        }else{
            break;
        }
    }

    // 阳光
    for(int i = 0;i<29;i++){
        _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/sunshine/%d.png"), i+1);
        loadimage(&imgSun[i], name);
    }

    // 僵尸：直接读取各状态文件夹的 PNG，缺帧则用最后一帧补齐，记录帧数避免闪烁
    for(int j = 0;j<ZM_COUNT;j++){
        auto loadSeq = [&](IMAGE* arr,int max,const TCHAR* fmt)->int{
            int last = -1;
            for(int i = 0;i < max;i++){
                _stprintf_s(name, sizeof(name)/sizeof(TCHAR), fmt, j, i+1);
                if(fileExist(name)){
                    loadimage(&arr[i], name);
                    last = i;
                }else{
                    break;
                }
            }
            if(last >= 0){
                for(int i = last+1;i < max;i++){
                    arr[i] = arr[last];
                }
            }
            return (last >= 0) ? (last + 1) : max;
        };
        zmWalkFrames[j]  = loadSeq(&imgZM[j][0],     22, _T("res/zm/%d/zm_walking/%d.png"));
        zmDeadFrames[j]  = loadSeq(&imgZmDead[j][0], 20, _T("res/zm/%d/zm_dead/%d.png"));
        zmEatFrames[j]   = loadSeq(&imgZmEat[j][0],  21, _T("res/zm/%d/zm_eat/%d.png"));
        zmStandFrames[j] = loadSeq(&imgZmStand[j][0],11, _T("res/zm/%d/zm_stand/%d.png"));
    }

    // 子弹
    _stprintf_s(name, sizeof(name)/sizeof(TCHAR), _T("res/bullets/bullet_normal.png"));
    loadimage(&imgBulletNormal, name);
    loadimage(&imgBulletBlast[5], _T("res/bullets/bullet_blast.png"));
    int w = imgBulletBlast[5].getwidth(), h = imgBulletBlast[5].getheight();
    for(int i = 0;i<5;i++){
        float k = (i+1)*0.17f;
        loadimage(&imgBulletBlast[i], _T("res/bullets/bullet_blast.png"), w*k, h*k, true);
    }

    // 其他
    loadimage(&imgChanzi, _T("res/chanzi.png"));
}
