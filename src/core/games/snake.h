#pragma once
#include "platform/buttons.h"
#define scale 4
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
void setupSnakeMap();