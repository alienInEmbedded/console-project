#include <iostream>
#include "platform/readComands.h"
#include "core/system/comandHendler.h"
#include "core/system/game.h"
#include "core/system/menu.h"
#include "core/system/pause.h"
#include "core/system/gameover.h"
#include "core/system/mapEditor.h"
#include "platform/display.h"
#include "platform/buttons.h"
#include "platform/memory.h"
#include "platform/sounds.h"
#include "platform/random.h"
#include "core/types.h"
State state=MENU;


int main(int argc, char* argv[])
{
    
   displayInit();
   setupMemory();
   buzzerInit();
   randomInit();
   setupReader();
  

    while (getRunning())
    {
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
 setDrawSpeed();
        
    }

    displayShutdown();

    return 0;
}