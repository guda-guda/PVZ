//专门用于声明资源相关的常量和包含资源头文件
#pragma once
#include <graphics.h>

enum { ZM_NORMAL,ZM_CONEHEAD,ZM_BUCKET,ZM_COUNT };                              //僵尸类型,ZM_NORMAL-普通僵尸,ZM_CONEHEAD-路障僵尸,ZM_BUCKET-铁桶僵尸
enum { WAN_DOU, XIANG_RI_KUI, UNATION_PLANT_COUNT};                             //不和僵尸产生交互的植物类型,WAN_DOU-豌豆射手,XIANG_RI_KUI-向日葵
enum { SHI_REN_HUA, ACTIONABLE_PLANT_COUNT };                                   //和僵尸产生交互的植物类型,SHI_REN_HUA-食人花
enum { SUNSHINE_DOWN, SUNSHINE_GROUND, SUNSHINE_COLLECT, SUNSHINE_PRODUCT };    //阳光球状态枚举
enum { CHOMPER_IDLE, CHOMPER_ATTACK, CHOMPER_DIGEST };                          //食人花状态枚举

//窗口尺寸
#define WIN_WIDTH 900
#define WIN_HEIGHT 600 

//植物相关外部资源
extern IMAGE imgBackground;
extern IMAGE imgBar;
extern IMAGE imgCards[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
extern IMAGE* imgPlant[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT][20];
extern IMAGE imgSun[29];
extern IMAGE imgChanzi;
//食人花相关图片资源
extern IMAGE imgChomperAttack[9];
extern IMAGE imgChomperDigest[6];
extern IMAGE imgChomperIdle[13];


//僵尸相关外部资源
extern IMAGE imgZM[ZM_COUNT][22];
extern IMAGE imgZmDead[ZM_COUNT][20];
extern IMAGE imgZmEat[ZM_COUNT][21];
extern IMAGE imgZmStand[ZM_COUNT][11];
extern int plantFrames[UNATION_PLANT_COUNT + ACTIONABLE_PLANT_COUNT];
extern int zmWalkFrames[ZM_COUNT];
extern int zmDeadFrames[ZM_COUNT];
extern int zmEatFrames[ZM_COUNT];
extern int zmStandFrames[ZM_COUNT];

//子弹相关外部资源
extern IMAGE imgBulletNormal;
extern IMAGE imgBulletBlast[6];

//资源加载函数
void loadAllResources();


