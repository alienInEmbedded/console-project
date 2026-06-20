#include <stdint.h>
#include <queue>
#include <cstring>
#include <iostream>
#include "comandHendler.h"
#include "platform/readComands.h"
#include "platform/writeInfo.h"
#include "platform/display.h"
#include "platform/timer.h"
#include "platform/buttons.h"
#include "game.h"
#include "menu.h"
#include "../types.h"

extern State state;
static bool debugState=false;
static bool steping=false;
static unsigned long stepTime=0;
const Comand comands[]={
    {"hello",test},
    {"reset",resetGame},
    {"restart",restartSystem},
    {"state",printGameState},
    {"debug",changeDebugState},
    {"next",nextFrame},
    {"status",printSystemState},
    {"left",simpleLeft},
    {"right",simpleRight},
    {"up",simpleUp},
    {"down",simpleDown}
};
const uint8_t comandsCount = sizeof(comands)/sizeof(comands[0]);
const char* cmd;
unsigned long debugTime=0;
std::queue<Buttons> debugQueue;

void nextFrame(){
if (!debugState){return;}
startGameTime();
getTime(&stepTime);
steping=true;
}

void test(){
sendInfo("hello Python");
}

void resetGame(){
if (state!=MENU){
state=GAME;
games[getSelected()].setup();
}
}

void restartSystem(){
state=MENU;
if(!getDisplayPower()){changeDisplayPower();}
}

void printGameState(){
if (state!=GAME){return;}
games[getSelected()].state();
}

void printSystemState(){
    if (debugState){sendInfo("debug");} else {sendInfo("no debug");}
    sendInt("state",state);
    if (state==GAME) {sendStr("current Game:",games[getSelected()].name);}
    sendInt("displayPower",getDisplayPower());
    stopConnection();
}

void changeDebugState(){
    debugState=!debugState;
    if (debugState){stopGameTime();}
    else{startGameTime();}
}

bool getStepingState(){
    return steping;
}

bool getDebugState(){
    return debugState;
}

void simpleLeft(){
debugQueue.push(LEFT);
}

void simpleRight(){
debugQueue.push(RIGHT);
}

void simpleUp(){
debugQueue.push(UP);
}

void simpleDown(){
debugQueue.push(DOWN);
}

void procesComand(){
     if (timer(games[getSelected()].frameTime,&stepTime)&&steping){
                steping=false;
                stopGameTime();
            }
     if(!haveComand()){return;}
    
      
            cmd=getComand();
            for(uint8_t i=0; i<comandsCount; i++)
            {
                if(strcmp(comands[i].name, cmd)==0)
                    comands[i].process();
            }
           
        }
