#include <stdint.h>
#include "game.h"
#include "platform/display.h"
#include "menu.h"
#include "../types.h"
#include "platform/buttons.h"
#include "game.h"
extern State state;
extern bool GameOver;
extern bool displayPower;
uint8_t selected=0; 
extern const uint8_t gamesCount;
//меню

void drawMenu(){

displayClear();
//указатель 
    if (selected == (gamesCount - 1))
      drawBox(10, 50, 100, 3);
    else
      drawBox(10, 30, 100, 3);
uint8_t drawPosition=selected;
if (drawPosition >= (gamesCount - 1)){
  drawPosition -= 1;
}
  printTextInPosition(10, 20, games[drawPosition].name);
printTextInPosition(10, 40, games[drawPosition+1].name);
displayDraw();
 }

void menuLoop(){
if (getButton()==POWER){changeDisplayPower();}
if (!getDisplayPower()){return;}
if (getButton() == UP && selected>0) {selected--;}
  if (getButton() == DOWN && selected<(gamesCount-1)) {selected++;}
  if (getButton() == SELECT) {
    state = GAME;
    games[selected].setup(); }
  drawMenu(); 
  }
  uint8_t getSelected(){
    return selected;
  }