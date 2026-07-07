#pragma once
#include "../types.h"
struct Eatman{
    struct Point point;
    int dx;
    int dy;
};
struct Enemy{
    struct Point point;
    int dx;
    int dy;
    uint8_t shag;
};
void setupEatman();
void eatmanLoop();
void drawEatman();
void updateEatman();
void rememberEatmanDirection();
void updateEatmanDirection();
bool countShag();
bool canMoveEatman();
void updateEnemys();
bool isGameOverEatman();
void updateEnemyShag();
void countDistance();
void setupEatmanMap();