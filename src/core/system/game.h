#pragma once
#include <stdint.h>
typedef void (*GameFunc)();
struct Game {
  const char* name;
  GameFunc setup;
  GameFunc loop;
  GameFunc state;
  int frameTime;
};
extern Game games[];
extern const uint8_t gamesCount;