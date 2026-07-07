#pragma once
#include <stdint.h>
#include "../core/types.h"
#include "platform/buttons.h"
enum Buttons{
UP, DOWN, LEFT, RIGHT, SELECT,POWER,LEN,NONE 
};
Buttons input();
Buttons updateHeldButtons();
bool isPressed(uint8_t pin);
Buttons getButton();
Buttons getHeldButton();
void changeButtons();
bool getRunning();
void getEvents();
void buttonsInit();
Buttons changeDebugButtons();
void procesSystemButtons();
void bufferButtons();
Buttons getBufferButtons();
Point getDrawPosition();
uint8_t getTypeOfBlock();
void updateEditor();