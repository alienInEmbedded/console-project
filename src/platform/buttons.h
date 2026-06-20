#pragma once
#include <stdint.h>
#include "../core/types.h"
#include "platform/buttons.h"
enum Buttons{
UP, DOWN, LEFT, RIGHT, SELECT,POWER,LEN,NONE 
};
Buttons input();
Buttons platformMove();
bool isPressed(uint8_t pin);
Buttons getButton();
Buttons getHeldButton();
void changeButtons();
bool getRunning();
void getEvents();
void buttonsInit();
Buttons changeDebugButtons();

