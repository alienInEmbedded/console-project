#include <stdint.h>
#include "platform/display.h"
#include "platform/sounds.h"
#include "game.h"
#include "platform/buttons.h"
#include "platform/memory.h"
#include "../types.h"
#include "menu.h"
extern State state;
// окончание игр
void GameOverLoop() {
  displayClear();
   printTextInPosition(20,30,"GAME OVER");
      printTextInPosition(10,50,"Press SELECT");
      displayDraw();
  if (getButton()==POWER){state=MENU;}
  if (getButton() == SELECT) {
    games[getSelectedGame()].setup();  
    state = GAME;
  }
}

void setupGameOver(uint8_t currentScore){
  generateSound(gameOverSound); 
  if (tryUpdateScore(currentScore))  {  writeInMemory(currentScore);}
  state=GAMEOVER; 
}