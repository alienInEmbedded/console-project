#pragma once
#include "platform/buttons.h"
#define size 10
#define scale 5
#define snakeStartX 3
#define snakeStartY 3
void setupSnake();
void snakeLoop();
void drawSnake();
void moveSnake(Buttons button);
void grow();
void updateSnake();
bool isGameOverSnake();
void spawnFood();
