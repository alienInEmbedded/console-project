#include <SDL.h>
#include "../../core/types.h"
#include "platform/buttons.h"
#include "platform/sounds.h"
#include "../../core/system/game.h"
#include "../../core/system/menu.h"
#include "../../core/system/comandHendler.h"
#include <queue>
#include <stdint.h>
static Buttons button = NONE;
static Buttons heldButton = NONE;
static bool running=true;
static Buttons previousButton=NONE;
static Buttons previousHeldButton=NONE;
static Buttons bufferButton=NONE;
static SDL_Event e;
static bool current=true;
static Point drawPoint={1,1};
static uint8_t blockType=0;
extern std::queue<Buttons> debugQueue;
extern State state;


void getEvents(){
while (SDL_PollEvent(&e))
        {
            switch(e.type){
            case SDL_QUIT:
                running = false;
                break;
            case SDL_KEYDOWN:
                if(e.key.keysym.sym ==SDLK_UP) {previousHeldButton=UP; if(e.key.repeat == 0){previousButton=UP; generateSound(buttonSound);} }
                if(e.key.keysym.sym ==SDLK_DOWN){previousHeldButton=DOWN; if(e.key.repeat == 0){ previousButton=DOWN; generateSound(buttonSound); } }
                if(e.key.keysym.sym ==SDLK_RIGHT){previousHeldButton=RIGHT;if(e.key.repeat == 0){previousButton=RIGHT; generateSound(buttonSound); } }
                if(e.key.keysym.sym ==SDLK_LEFT){previousHeldButton=LEFT;if(e.key.repeat == 0){previousButton=LEFT; generateSound(buttonSound); }}
                if(e.key.keysym.sym ==SDLK_s){previousHeldButton=SELECT; if(e.key.repeat == 0){previousButton=SELECT; generateSound(buttonSound); }}
                if(e.key.keysym.sym ==SDLK_p){previousHeldButton=POWER; if(e.key.repeat == 0){previousButton=POWER; generateSound(buttonSound); }}
                break;
            case SDL_KEYUP:
                previousHeldButton = NONE;
                break;
            case SDL_MOUSEMOTION:
                drawPoint.x = e.motion.y/16;
                drawPoint.y = e.motion.x/16;
                break;
            case SDL_MOUSEWHEEL:
                if (e.wheel.y > 0){blockType++; 
                    if(blockType>=games[getSelectedGame()].colBlocks){blockType=0;}
                }
                if (e.wheel.y < 0){
                    if (blockType==0){blockType=games[getSelectedGame()].colBlocks-1; return;}
                    blockType--; 
                }
                break;
            }
}
}



Buttons input(){
Buttons change=previousButton;
previousButton=NONE;
return change;
}

Buttons updateHeldButtons(){
    return previousHeldButton;
}

bool isPressed(uint8_t pin){
return false;
}

Buttons getButton(){
    return button;
}

Buttons getHeldButton(){
    return heldButton;
}

void changeButtons(){
getEvents();
if(getDebugState()&&!getStepingState()){return;}
if(getDebugState()){
    Buttons buferButton=changeDebugButtons();
button=buferButton;
heldButton=buferButton;
return;
}
    button=input();
    heldButton=updateHeldButtons();
}

bool getRunning(){
    return running;
}
void buttonsInit(){
}

Buttons changeDebugButtons(){
if(!debugQueue.empty()){
Buttons b = debugQueue.front();
debugQueue.pop();
return b;
}
return NONE;
}

void procesSystemButtons(){
if (getButton()==POWER){state=MENU;}
if (getButton()==SELECT){state=PAUSE;}
}

void bufferButtons(){
   if (getButton()!=NONE) bufferButton=getButton();
}

Buttons getBufferButtons(){
    return bufferButton;
}

Point getDrawPosition(){
  return drawPoint;
}

uint8_t getTypeOfBlock(){
return games[getSelectedGame()].blocks[blockType];
}

void updateEditor(){

}