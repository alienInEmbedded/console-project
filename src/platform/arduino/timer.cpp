#include <Arduino.h>
#include "platform/timer.h"
static unsigned long gameSkiped=0;
static unsigned long stopTime=0;
bool timer(int delay,unsigned long* curentTime){
  if ((getRealTime()-*curentTime)>delay){*curentTime=getRealTime(); return true;}
  else {return false;} 
}

void getTime(unsigned long* curentTime){
  *curentTime=getRealTime();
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