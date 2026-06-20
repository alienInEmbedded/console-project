#include <Arduino.h>
#include "platform/buttons.h"
#include "../../core/types.h"
#include "platform/sounds.h"
#include "platform/timer.h"
#include "../../core/system/comandHendler.h"
#include <queue>
#define button_delay 50
static Buttons button = NONE;
static Buttons heldButton = NONE;
static unsigned long previousButtonTime=0;
const static byte pins[LEN]={25,26,27,32,33,4};
static bool prevPins[LEN]={HIGH,HIGH,HIGH,HIGH,HIGH,HIGH};
extern std::queue<Buttons> debugQueue;



//обработка кнопок
bool isPressed(byte pin) {
  bool curr = digitalRead(pin);
  if (prevPins[pin] == HIGH && curr == LOW) {
    prevPins[pin] = curr;
generateSound(buttonSound);
    return true;
  }
  prevPins[pin] = curr;
  return false;
}

Buttons input() {

  if (timer(button_delay,&previousButtonTime)){return NONE;}   // антидребезг
  if (isPressed(pins[POWER])) return POWER;
  if (isPressed(pins[LEFT])) return LEFT;
  if (isPressed(pins[RIGHT])) return RIGHT;
  if (isPressed(pins[UP])) return UP;
  if (isPressed(pins[DOWN])) return DOWN;
  if (isPressed(pins[SELECT])) return SELECT;
  return NONE;
}

Buttons platformMove(){
if(digitalRead(pins[LEFT])==LOW) {return LEFT;}
  if(digitalRead(pins[RIGHT])==LOW) {return RIGHT;}
  return NONE; }

Buttons getButton(){
  return button;
}
Buttons getHeldButton(){
  return heldButton;
}
void changeButtons(){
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
  return false;
}
void getEvents(){
  
}
void buttonsInit(){
for (byte i=0; i<LEN; i++){
  pinMode(pins[i],INPUT_PULLUP);
}    
}

Buttons changeDebugButtons(){
if(!debugQueue.empty()){
Buttons b = debugQueue.front();
debugQueue.pop();
return b;
}
return NONE;
}