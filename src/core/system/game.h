#pragma once
#include <stdint.h>
typedef void (*GameFunc)();
const uint8_t patternCols=2;
extern const GameFunc gameMapsPatterns[];
enum Blocks{
EMPTY=1,
WALL=255,
CURSOR=254
};
struct Game {
  const char* name;
  GameFunc setup;
  GameFunc loop;
  GameFunc state;
  int frameTime;
  const uint8_t* blocks;
  const uint8_t colBlocks;
  const uint8_t patternNumber;
  const uint8_t* maps;
  const uint8_t mapsCount;
};
extern Game games[];
const uint8_t gamesCount=5;
void getFirstPattern();
void getSecondPattern();