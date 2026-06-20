#include <SDL.h>
#include "../../core/types.h"
#include "platform/buttons.h"
#include "platform/sounds.h"
#include "../../core/system/comandHendler.h"
#include <queue>
#include <stdint.h>
static Buttons button = NONE;
static Buttons heldButton = NONE;
static bool running=true;
static Buttons previousButton=NONE;
static Buttons previousHeldButton=NONE;
static SDL_Event e;
static bool current=true;
extern std::queue<Buttons> debugQueue;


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
            }
}
}


Buttons input(){
Buttons change=previousButton;
previousButton=NONE;
return change;
}

Buttons platformMove(){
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
    Buttons bufferButton=changeDebugButtons();
button=bufferButton;
heldButton=bufferButton;
return;
}
    button=input();
    heldButton=platformMove();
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