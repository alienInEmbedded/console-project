#include <Arduino.h>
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
  return millis()-gameSkiped;
}

void stopGameTime(){
stopTime=millis();
}

void startGameTime(){
gameSkiped+=millis()-stopTime;
}