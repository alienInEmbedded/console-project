#include <Arduino.h>
#include "core/types.h"
#include "platform/sounds.h"
#include "core/system/game.h"
#include "core/games/snake.h"
#include "core/games/pong.h"
#include "core/games/flappyBird.h"
#include "platform/buttons.h"
#include "platform/memory.h"
#include "core/system/menu.h"
#include "core/system/pause.h"
#include "platform/random.h"
#include "platform/display.h"
#include "core/system/gameover.h"
#include "core/system/comandHendler.h"
#include "core/system/mapEditor.h"

State state=MENU;
  void setup() {

   
  randomInit();
  displayInit();
  displayClear();
buttonsInit();
  buzzerInit();
  setupMemory();
  Serial.begin(115200);
  }
  
  void loop(){
  changeButtons();
  displayVoid();
  procesComand();
  if(!getDebugState() || getStepingState()){
 
 switch(state){
  case MENU:  menuLoop(); break; 
  case GAME:  games[getSelectedGame()].loop(); break;
  case PAUSE: pauseLoop(); break; 
  case GAMEOVER: GameOverLoop(); break;
  case EDIT: mapEditorLoop(); break;
  } 
}
  
  }