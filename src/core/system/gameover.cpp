#include <stdint.h>
#include "platform/display.h"
#include "game.h"
#include "platform/buttons.h"
#include "../types.h"
extern State state;
extern uint8_t selected;
// окончание игр
void GameOverLoop() {
  displayClear();
   printTextInPosition(20,30,"GAME OVER");
      printTextInPosition(10,50,"Press SELECT");
      displayDraw();
  if (getButton()==POWER){state=MENU;}
  if (getButton() == SELECT) {
    games[selected].setup();  
    state = GAME;
  }
}