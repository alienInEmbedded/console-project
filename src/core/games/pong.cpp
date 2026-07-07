#include <stdint.h>
#include "platform/display.h"
#include "pong.h"
#include "../types.h"
#include "platform/buttons.h"
#include "platform/memory.h"
#include "platform/sounds.h"
#include "platform/writeInfo.h"
#include "../../core/system/gameover.h"
#include "../../core/system/game.h"
#include "../../core/system/menu.h"
#include "iostream"
static bool GameOver;
Ball ball;
static Platform platform;
static uint8_t currentScore;
extern uint8_t gamePole[width][height];

void setupPong(){
platform.x=startPlatformX;
platform.y=startPlatformY;
ball.x=startBallX,ball.y=startBallY;
ball.speedX=15,ball.speedY=0;
currentScore=0;
GameOver=false; 
loadMap(games[getSelectedGame()].maps[0]);
}

void updatePlatform(){
if (getHeldButton()==LEFT && platform.y/10>4){ platform.y-=platformSpeed; }
if (getHeldButton()==RIGHT && platform.y/10+platformLength/10<124){ platform.y+=platformSpeed; } 
}

void updateBall(){

int newBallx=int((ball.x+ball.speedX)/40);
int newBally=int((ball.y+ball.speedY)/40);
if (newBallx >= height)
{
    GameOver = true;
    return;
}

if(gamePole[newBally][newBallx]==255){
  if (gamePole[int(ball.y/40)][newBallx]==255){ ball.speedX = -ball.speedX; generateSound(wallHeatSound);}
  if (gamePole[newBally][int(ball.x/40)]==255){ ball.speedY = -ball.speedY; generateSound(wallHeatSound);}
}

int yRightPlatform=platform.y+platformLength;
int center=(platform.y+yRightPlatform)/2;
int ugol=-(center-(ball.y+ball.speedY)); // угол отскока мяча зависит от точки касания платформы
 
  if (ball.x >= platform.x &&
      ball.y >= platform.y &&
      ball.y <= yRightPlatform) {
      ball.speedX = -ball.speedX;
      ball.speedY = ugol/4;
      generateSound(platformHeatSound);
      currentScore++;
  }
ball.x+=ball.speedX;
ball.y+=ball.speedY;
}

void drawPong(){
displayClear();
 for(uint8_t i=0; i<height; i++){
    for(uint8_t j=0; j<width; j++){
if(gamePole[j][i]==255){
    drawBox(j*4,i*4,4,4);
}
    }
}
 drawBox(platform.y/10, platform.x/10, platformLength/10, platformWidth);
 drawDisc(ball.y/10, ball.x/10, ballRadius);

     printTextInPosition(10,10,currentScore);
      printTextInPosition(90,10,getGameRecord());
    
      displayDraw();
}

void pongLoop(){   
  if (GameOver) { setupGameOver(currentScore);}
   procesSystemButtons();
     updatePlatform();
     updateBall();
    drawPong(); 
  }