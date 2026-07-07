#pragma once
#include <stdint.h>
#include "../core/system/game.h"
#define INIT_ADDR 4999
#define MAGIC 42 
const int mapSize=512;
uint8_t readFromMemory(uint8_t addr);
void writeInMemory(uint8_t score);
void setupMemory();
bool tryUpdateScore(uint8_t currentScore);
uint8_t getGameRecord();
void loadMap(uint8_t number);
void saveMap(uint8_t number);