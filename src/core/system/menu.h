#pragma once
#include <stdint.h>
void drawMenu();
void menuLoop();
uint8_t getSelectedGame();
typedef void (*onButtonFunc)();

struct MenuPoint{
const char* name;
onButtonFunc onSelect;
const uint8_t gameNumber;
};

struct Menu{
    MenuPoint* menuPoints;
    const uint8_t size;
    uint8_t selected;
    onButtonFunc onPower;
};

void mainSelect();

void mainPower();

void editorSelect();

void editorPower();

void selectEditor();

uint8_t getSelectedItem();