#include <SDL.h>
#include <stdint.h>
#include "platform/timer.h"
static unsigned long gameSkiped=0;
static unsigned long stopTime=0;

bool timer(int delay,unsigned long* previousTime){
    if ((getRealTime()-*previousTime)>delay){*previousTime=getRealTime(); return true;}
  else {return false;} 
}

void getTime(unsigned long* previousTime){
*previousTime=getRealTime();
}

unsigned long getRealTime(){
return SDL_GetTicks()-gameSkiped;
}

void stopGameTime(){
stopTime=SDL_GetTicks();
}

void startGameTime(){
gameSkiped+=SDL_GetTicks()-stopTime;
}