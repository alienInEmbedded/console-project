#include <Arduino.h>
#include "platform/buttons.h"
#include "../../core/types.h"
#include "platform/sounds.h"
#include "platform/timer.h"
#include "../../core/system/menu.h"
#include "../../core/system/game.h"
#include "../../core/system/comandHendler.h"
#include "../../core/types.h"
#include <queue>
#define button_delay 50
static Buttons button = NONE;
static Buttons heldButton = NONE;
static Buttons bufferButton=NONE;
static unsigned long previousButtonTime=0;
const static byte pins[LEN]={25,26,27,32,33,4};
static bool prevPins[LEN]={HIGH,HIGH,HIGH,HIGH,HIGH,HIGH};
static Point drawPoint={1,1};
static uint8_t blockType=0;
extern std::queue<Buttons> debugQueue;
extern State state;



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

Buttons updateHeldButtons(){
  if(digitalRead(pins[SELECT])==LOW) {return SELECT;}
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
    Buttons buferButton=changeDebugButtons();
button=buferButton;
heldButton=buferButton; 
return;
}
button=input();
heldButton=updateHeldButtons();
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

void procesSystemButtons(){
if (getButton()==POWER){state=MENU;}
if (getButton()==SELECT){state=PAUSE;}  
}

void bufferButtons(){
    if(getButton()!=NONE) bufferButton=getButton();
}

Buttons getBufferButtons(){
  return bufferButton;
}

void updateEditor(){
  if (state!=EDIT){return;}
  if (getHeldButton()==SELECT && getButton()==UP){
    blockType++;
    if(blockType>=games[getSelectedGame()].colBlocks){blockType=0;}
    return;
}
if (getHeldButton()==SELECT && getButton()==DOWN){
  if (blockType==0){blockType=games[getSelectedGame()].colBlocks-1; return;}
                    blockType--; 
                    return;
}
if (getButton()==DOWN && drawPoint.x+1<height-1){drawPoint.x+=1;}
if (getButton()==UP && drawPoint.x-1>=1){drawPoint.x-=1;}
if (getButton()==RIGHT && drawPoint.y+1<width-1){drawPoint.y+=1;}
if (getButton()==LEFT && drawPoint.y-1>=1){drawPoint.y-=1;}
}


Point getDrawPosition(){
  return drawPoint;
}

uint8_t getTypeOfBlock(){
return games[getSelectedGame()].blocks[blockType];
}