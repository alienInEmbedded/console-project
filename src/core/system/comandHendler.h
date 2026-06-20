#pragma once
typedef void (*handleFunction)();
struct Comand{
const char* name;
handleFunction process;
};
void procesComand();
void test();
void resetGame();
void restartSystem();
void printGameState();
void changeDebugState();
void nextFrame();
bool getDebugState();
bool getStepingState();
void printSystemState();
void simpleUp();
void simpleDown();
void simpleRight();
void simpleLeft();