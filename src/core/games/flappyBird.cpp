#include <iostream>
#include <stdint.h>
#include "platform/display.h"
#include "platform/random.h"
#include "flappyBird.h"
#include "platform/buttons.h"
#include "../types.h"
#include "platform/memory.h"
#include "platform/sounds.h"
#include "platform/timer.h"
#include "platform/writeInfo.h"
#include "../../core/system/gameover.h"

static bool GameOver;
Bird bird;
static uint8_t pipesTek;
Pipe pipes[10];
static uint8_t currentScore;
static int pipeDelay;
static unsigned long flappyBirdTime=0;

void setupFlappyBird(){
  for (uint8_t i=0; i<=9; i++){
    pipes[i].y=0;
    pipes[i].pipe1x=0;
  }
  pipesTek=0;
  bird.x=300;
  bird.velocity=3;
  currentScore=0;
  GameOver=false;}

void newPipe(){
pipes[pipesTek].y=108;
pipes[pipesTek].pipe1x=getRandom(10,40);
pipes[pipesTek].scored=true;
pipesTek++;
pipeDelay=getRandom(500,800);
}

void updateBird(){
  if (getButton()==UP){bird.velocity=-15;}
  bird.velocity+=1;
  bird.x+=bird.velocity;
}

void updatePipes(){
  for (uint8_t i=0; i<pipesTek; i++){
  pipes[i].y-=2;  
  }
  if (pipes[0].y<0){  
for(uint8_t i=0; i<pipesTek; i++){
  pipes[i].y=pipes[i+1].y;
  pipes[i].pipe1x=pipes[i+1].pipe1x;
  pipes[i].scored=pipes[i+1].scored;
}
pipesTek--;
  }
  if(timer(pipeDelay,&flappyBirdTime))  {
  newPipe(); }
}
bool isGameOverFlappyBird(){
  if (bird.x/10>64 || bird.x/10<1){return true;}
  if ((bird.x/10<pipes[0].pipe1x || bird.x/10>(pipes[0].pipe1x+pipe_window))&&(pipes[0].y<bird_y && (pipes[0].y+pipe_length)>bird_y)){return true;}
  if (pipes[0].y+pipe_length<bird_y && pipes[0].scored){pipes[0].scored=false; currentScore++;}
  return false;}

void drawFlappyBird(){
displayClear();
  drawDisc(bird_y, bird.x/10, ballRadius);
  for(uint8_t i=0; i<pipesTek; i++){
  drawBox(pipes[i].y, 1, pipe_length, pipes[i].pipe1x);
  drawBox(pipes[i].y, pipes[i].pipe1x+pipe_window, pipe_length, 44-pipes[i].pipe1x);
  }
     printTextInPosition(10,10,currentScore);
      printTextInPosition(90,10,getGameRecord());
      displayDraw();
}

void flappyBirdLoop(){   
  if (GameOver) { setupGameOver(currentScore);}
procesSystemButtons();
  
  updateBird();
  updatePipes();
  GameOver = isGameOverFlappyBird();
  drawFlappyBird(); 
}
