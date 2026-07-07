#include <stdint.h>
#include "game.h"
#include "../games/debug/debugFlappyBird.h"
#include "../games/debug/debugTetris.h"
#include "../games/debug/debugPong.h"
#include "../games/debug/debugSnake.h"
#include "../games/debug/debugEatman.h"
#include "../games/tetris.h"
#include "../games/flappyBird.h"
#include "../games/pong.h"
#include "../games/snake.h"
#include "../games/eatman.h"

static const uint8_t snakeBlocks[]={EMPTY,WALL,CURSOR};
static const uint8_t pongBlocks[]={EMPTY,WALL,CURSOR};
static const uint8_t eatmanBlocks[]={EMPTY,WALL,CURSOR};
uint8_t gamePole[width][height];
static const uint8_t snakeMaps[]={0};
static const uint8_t pongMaps[]={1};
static const uint8_t eatmanMaps[]={0};

void getFirstPattern(){
    for(uint8_t i=0; i<height; i++){
    for(uint8_t j=0; j<width; j++){
if(i==0 || j==0 || i==height-1 || j==width-1){
    gamePole[j][i]=255;
} else
gamePole[j][i]=0;
    }
}
}

void getSecondPattern(){
for(uint8_t i=0; i<height; i++){
    for(uint8_t j=0; j<width; j++){
if(j==0 || i==0 || j==width-1){
    gamePole[j][i]=255;
} else
gamePole[j][i]=0;
    }
}
}


const GameFunc gameMapsPatterns[]={
  getFirstPattern,
  getSecondPattern
};

// масив игр и их главных функций
Game games[] = {
  {"Snake     ", setupSnake, snakeLoop,printSnakeState,700,snakeBlocks,3,0,snakeMaps,1},
  {"Pong      ", setupPong, pongLoop,printPongState,500,pongBlocks,3,1,pongMaps,1},
  {"flappyBird", setupFlappyBird,flappyBirdLoop,printFlappyBirdState,500},
  {"tetris    ",setupTetris,tetrisLoop,printTetrisState,1000},
  {"eatman    ",setupEatman,eatmanLoop,printEatmanState,1000,eatmanBlocks,3,0,eatmanMaps,1}
};

