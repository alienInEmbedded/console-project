#pragma once
#include <stdint.h>
#define ballRadius 2.5
#define bird_y 20
#define pipe_length 10
#define pipe_window 20
struct Bird {int x; int velocity;};
struct Pipe{int y; uint8_t pipe1x; bool scored;};
void setupFlappyBird();
void newPipe();
void updateBird();
void updatePipes();
bool isGameOverFlappyBird();
void drawFlappyBird();
void flappyBirdLoop();

