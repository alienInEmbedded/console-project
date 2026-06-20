#include <stdint.h>
#include "platform/display.h"
#include "pong.h"
#include "../types.h"
#include "platform/buttons.h"
#include "platform/memory.h"
#include "platform/sounds.h"
#include "platform/writeInfo.h"
// игра понг
extern State state;
static bool GameOver;
Ball ball;
static Platform platform;
static uint8_t pongScore;
static uint8_t currentScore;


void setupPong(){
platform.x=startPlatformX;
platform.y=startPlatformY;
ball.x=startBallX,ball.y=startBallY;
ball.speedX=15,ball.speedY=0;
currentScore=0;
GameOver=false; 
pongScore=readFromMemory(PONG_SCORE_ADDR);}

void updatePlatform(){
if (getHeldButton()==LEFT && platform.y/10>6){ platform.y-=platformSpeed; }
if (getHeldButton()==RIGHT && platform.y/10<102){ platform.y+=platformSpeed; } }

void updateBall(){
ball.x+=ball.speedX;
ball.y+=ball.speedY;
int yRightPlatform=platform.y+platformLength;
int center=(platform.y+yRightPlatform)/2;
int ugol=-(center-ball.y); // угол отскока мяча зависит от точки касания платформы
  if (ball.x/10 <= 6) {ball.speedX = -ball.speedX; generateSound(wallHeatSound);}
  if (ball.y/10 <= 7 || ball.y/10>=119.5){ ball.speedY = -ball.speedY; generateSound(wallHeatSound);}
  if (ball.x >= platform.x &&
      ball.y >= platform.y &&
      ball.y <= yRightPlatform) {
      ball.speedX = -ball.speedX;
      ball.speedY = ugol/4;
      generateSound(platformHeatSound);
      currentScore++;
  }
}

bool isGameOverPong(){
if (ball.x/10 > 70) { return true; }
return false; }



void drawPong(){
displayClear();
 drawBox(1, 1, 6, 64); 
 drawBox(7, 1, 122, 5);
 drawBox(123, 6, 5, 59); 
 drawBox(platform.y/10, platform.x/10, platformLength/10, platformWidth);
 drawDisc(ball.y/10, ball.x/10, ballRadius);

     printTextInPosition(10,10,currentScore);
      printTextInPosition(90,10,pongScore);
      displayDraw();
}



void pongLoop(){   
  if (!GameOver) {
   if (getButton()==POWER){state=MENU;} 
   if (getButton()==SELECT){state=PAUSE; }
      GameOver = isGameOverPong();  
     updatePlatform();
     updateBall();
    drawPong(); }
  else { 
    if (state!=GAMEOVER) {generateSound(gameOverSound);}
    if (tryUpdateScore(currentScore,pongScore)){ writeInMemory(currentScore,PONG_SCORE_ADDR); pongScore = currentScore; }
  state=GAMEOVER; 
 } 
   }

