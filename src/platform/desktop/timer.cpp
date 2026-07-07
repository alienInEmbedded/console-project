#include <SDL.h>
#include <iostream>
#include <stdint.h>
#include "platform/timer.h"
static unsigned long gameSkiped=0;
static unsigned long stopTime=0;
static unsigned long curentTime=0;

bool timer(int delay,unsigned long* curentTime){
  if ((getRealTime()-*curentTime)>delay){*curentTime=getRealTime(); return true;}
  else {return false;} 
}

void getTime(unsigned long* curentTime){
*curentTime=getRealTime();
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