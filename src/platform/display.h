#pragma once
#include <stdint.h>
void displayClear();
void displayDraw();
void drawBox(int a,int b,int c,int d);
void printTextInPosition(int a,int b,const char* text);
void printTextInPosition(int a,int b,int text);
void printTextInPostition(int a, int b, uint8_t text);
void drawDisc(float a,float b, int r);
void displayInit();
void displayShutdown();
void displayVoid();
void changeDisplayPower();
void setDrawSpeed();
bool getDisplayPower();
void drawFrame(int a,int b,int c, int d);