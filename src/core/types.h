#pragma once
#include <stdint.h>
//повсеместные типы
enum State{
  MENU, GAME,PAUSE,GAMEOVER,EDIT
};
struct Point{ int x; int y; };
const uint8_t width=32;
const uint8_t height=16;
