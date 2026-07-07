#include <stdint.h>
#include "../games/pong.h"
#include "../games/snake.h"
#include "../games/eatman.h"
#include "../system/mapEditor.h"
#include "game.h"
#include "platform/display.h"
#include "menu.h"
#include "../types.h"
#include "platform/buttons.h"
#include "game.h"
extern State state;
extern bool displayPower;
uint8_t selected=0; 
extern const uint8_t gamesCount;
//меню
MenuPoint mainMenuPoints[]{
  {"snake     ",mainSelect,0},
  {"pong      ",mainSelect,1},
  {"flappyBird",mainSelect,2},
  {"tetris    ",mainSelect,3},
  {"eatman    ",mainSelect,4},
  {"editor    ", selectEditor,5}
};

Menu mainMenu{
  mainMenuPoints,
  6,
  0,
  mainPower
};

MenuPoint editorMenuPoints[]{
  {"snake ",editorSelect,0},
  {"pong  ",editorSelect,1},
  {"eatman",editorSelect,4}
};

Menu editorMenu{
editorMenuPoints,
3,
0,
editorPower
};

Menu* currentMenu=&mainMenu;

void drawMenu(){
displayClear();
//указатель 
    if (currentMenu->selected == (currentMenu->size - 1))
      drawBox(10, 50, 100, 3);
    else
      drawBox(10, 30, 100, 3);
uint8_t drawPosition=currentMenu->selected;
if (drawPosition >= (currentMenu->size - 1)){
  drawPosition -= 1;
}
  printTextInPosition(10, 20, currentMenu->menuPoints[drawPosition].name);
printTextInPosition(10, 40, currentMenu->menuPoints[drawPosition+1].name);
displayDraw();
 }

void menuLoop(){
if (getButton()==POWER){currentMenu->onPower(); }
if (!getDisplayPower()){return;}
if (getButton() == UP && currentMenu->selected>0) {currentMenu->selected--;}
  if (getButton() == DOWN && currentMenu->selected<(currentMenu->size-1)) {currentMenu->selected++;}
  if (getButton() == SELECT) { currentMenu->menuPoints[getSelectedItem()].onSelect(); }
  drawMenu(); 
  }

  uint8_t getSelectedGame(){
    return currentMenu->menuPoints[currentMenu->selected].gameNumber;
  }

uint8_t getSelectedItem(){
  return currentMenu->selected;
}

void mainSelect(){
state=GAME;
games[getSelectedGame()].setup();
}

  void mainPower(){
changeDisplayPower();
  }

  void editorSelect(){
    state=EDIT;
    setupMapEditor();
  }

  void editorPower(){
currentMenu=&mainMenu;
  }

  void selectEditor(){
    currentMenu=&editorMenu;
  }