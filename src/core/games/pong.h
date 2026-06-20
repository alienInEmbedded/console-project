#pragma once
#include "../types.h"
#define platformLength 210
#define platformWidth  4
#define ballRadius 2.5
#define platformSpeed 20
#define startPlatformX 600
#define startPlatformY 550
#define startBallX 75
#define startBallY 585
struct Ball{int x; int y; int speedX; int speedY; };
struct Platform{int x; int y;};
void setupPong();
void updatePlatform();
void updateBall();
bool isGameOverPong();
void drawPong();
void pongLoop();

