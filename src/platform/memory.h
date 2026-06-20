#pragma once
#include <stdint.h>
#define SNAKE_SCORE_ADDR 0
#define PONG_SCORE_ADDR  10
#define FLAPPY_BIRD_SCORE_ADDR 20
#define TETRIS_SCORE_ADDR 30
#define INIT_ADDR 100
#define MAGIC 42
uint8_t readFromMemory(uint8_t addr);
void writeInMemory(uint8_t score,uint8_t addr);
void setupMemory();
bool tryUpdateScore(uint8_t currentScore,uint8_t score);
