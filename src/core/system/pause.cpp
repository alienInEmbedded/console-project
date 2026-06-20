#include "pause.h"
#include "platform/display.h"
#include "game.h"
#include "platform/buttons.h"
#include "../types.h"

extern State state;
//пауза
void pauseLoop() {
displayClear();
   printTextInPosition(20,30,"PAUSED");
      printTextInPosition(10,50,"Press SELECT");
      displayDraw();
  if (getButton()==POWER){ state=MENU;}
  if (getButton() == SELECT) {
    state = GAME;
  }
}
