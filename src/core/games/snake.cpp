#include <stdint.h>
#include "platform/display.h"
#include "platform/random.h"
#include "snake.h"
#include "../types.h"
#include "platform/buttons.h"
#include "platform/timer.h"
#include "platform/memory.h"
#include "platform/sounds.h"
#include "platform/writeInfo.h"
#define snake_delay 700
static Point snakeBody[15];
uint8_t speedX=0, speedY=1,foodX,foodY,snakeLength;
extern State state;
static bool GameOver;
static uint8_t snakeScore;
static uint8_t currentScore=0;
static bool snakeMove;
static unsigned long previousSnakeTime=0;

//игра змейка
void setupSnake(){
snakeBody[0].x=snakeStartX;
snakeBody[0].y=snakeStartY;
snakeLength=0;
snakeMove=false;
GameOver = false;
spawnFood(); 
drawSnake(); 
currentScore=0;
speedX=0;
speedY=1;
snakeScore=readFromMemory(SNAKE_SCORE_ADDR);
}

void drawSnake(){
      displayClear();
        for (uint8_t i = 0; i <= snakeLength; i++) {
        drawBox(snakeBody[i].y * scale, snakeBody[i].x * scale, scale, scale);} 
       drawBox(foodY * scale, foodX * scale, scale, scale);
          printTextInPosition(10,10,currentScore);
      printTextInPosition(90,10,snakeScore);
      displayDraw();
  }



void moveSnake(Buttons button){
    if ((button==UP)&&(speedX==0)){speedX=-1; speedY=0; snakeMove=true;}
        else if((button==DOWN)&&(speedX==0)){speedX=1; speedY=0; snakeMove=true;}
        else if((button==LEFT)&&(speedY==0)){speedX=0; speedY=-1; snakeMove=true;}
        else if((button==RIGHT)&&(speedY==0)){speedX=0; speedY=1; snakeMove=true;} 
       }

void grow(){ 
  snakeLength++;  
  snakeBody[snakeLength] = snakeBody[snakeLength - 1]; 
generateSound(eatSound);
}
 

void updateSnake() {
    for (uint8_t i = snakeLength; i > 0; i--) {
        snakeBody[i] = snakeBody[i - 1]; }
    snakeBody[0].x += speedX;  
    snakeBody[0].y += speedY; }
 
    
bool isGameOverSnake(){ 
      int nx = snakeBody[0].x;  
      int ny = snakeBody[0].y;
    if ((nx>=size)||(ny>=size)){ 
      return true; }
      //проверка столкновений с собой
for (uint8_t i = 1; i <= snakeLength; i++) {
    if (snakeBody[0].x == snakeBody[i].x && snakeBody[0].y == snakeBody[i].y) {
        return true;  } }
    return false; }

void spawnFood(){
    currentScore++;
    while (true) {
    foodX = getRandom(0,size); foodY = getRandom(0,size);
    uint8_t found = 0;
    for (uint8_t i = 0; i <= snakeLength; i++) {
        if (foodX == snakeBody[i].x && foodY == snakeBody[i].y) {
            found = true;
            break; } } if (!found) { break; } } }

void snakeLoop() {
if (!GameOver) {
if (getButton()==POWER){state=MENU;}
  if (!snakeMove){  //защита от разворота
     moveSnake(getButton());} 
   if (getButton()==SELECT){state=PAUSE;  }
   if (!timer(snake_delay,&previousSnakeTime)) {return;}
   snakeMove=false;
   if (snakeBody[0].x == foodX && snakeBody[0].y == foodY){
    grow(); 
    spawnFood(); }
    updateSnake(); 
    GameOver = isGameOverSnake();  
    drawSnake(); }
  else {  
    if (state!=GAMEOVER) {generateSound(gameOverSound); }
  if (tryUpdateScore(currentScore,snakeScore))  {  writeInMemory(currentScore,SNAKE_SCORE_ADDR);  snakeScore = currentScore;}
  state=GAMEOVER; 
    } 
    }

