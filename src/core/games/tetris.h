#pragma once
#include <stdint.h>
#include "../types.h"

#define pole_width 12
#define pole_height 12
#define block_cols 4
#define start_center 4
#define tetris_delay 1000
struct Figure{uint8_t centerNumber; uint8_t position; const char name; Point points[4];};
void setupTetris();
void tetrisLoop();
void drawTetris();
bool isGameOverTetris();
void changeFigure();
void updateFigure();
void rotateFigure();
void updatePole();
bool canMoveDown();
bool canMoveRight();
bool canMoveLeft();
bool canRotateFigure(Figure figure,int* rotateShift);
