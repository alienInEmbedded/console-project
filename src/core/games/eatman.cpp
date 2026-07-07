#include "eatman.h"
#include <stdint.h>
#include <queue>
#include "../types.h"
#include "../../core/system/gameover.h"
#include "../../core/system/game.h"
#include "../../core/system/menu.h"
#include "platform/buttons.h"
#include "platform/display.h"
#include "platform/sounds.h"
#include "platform/random.h"
#include "platform/memory.h"
#include "platform/timer.h"
static const uint8_t eatmanDelay=1000;
static unsigned long eatmanTime=0;
static bool GameOver;
static uint8_t shag=0;
static uint8_t bufferShag=0;
static uint8_t currentScore;
extern uint8_t gamePole[width][height];
static bool canMovePlayer;
static const Point shags[4]={{0,1},{0,-1},{1,0},{-1,0}};
std::queue<uint8_t> step;
std::queue<Point> points;

struct Eatman eatman={
    {1,1},
    0,
    1
};

struct Enemy enemys[3]={
{{height-1,1},-1,0},
{{height-1,width-1},0,-1},
{{1,width-1},0,-1}
};



void setupEatman(){
canMovePlayer=true;
bufferShag=0;
currentScore=0;
enemys[0].point.x=height-2;
enemys[0].point.y=1;
enemys[1].point.x=height-2;
enemys[1].point.y=width-2;
enemys[2].point.x=1;
enemys[2].point.y=width-2;
eatman.point.x=1;
eatman.point.y=1;
GameOver=false;
canMovePlayer=canMoveEatman();
loadMap(games[getSelectedGame()].maps[0]);
} 



void rememberEatmanDirection(){
    bufferButtons();
}

void updateEatman(){
eatman.point.x+=eatman.dx;
eatman.point.y+=eatman.dy;
}

bool canMoveEatman(){
if (gamePole[eatman.point.y+eatman.dy][eatman.point.x+eatman.dx]==255) {return false;}
return true;
}

void updateEatmanDirection(){
    if (getBufferButtons()==UP){ eatman.dx=-1; eatman.dy=0; }
    if (getBufferButtons()==DOWN){eatman.dx=1; eatman.dy=0; }
    if (getBufferButtons()==LEFT){eatman.dx=0; eatman.dy=-1;}
    if (getBufferButtons()==RIGHT){eatman.dx=0; eatman.dy=1;}
}

void updateEnemys(){
    uint8_t min=255;
    for(uint8_t i=0; i<3; i++){
    min=255;
    for(uint8_t j=0; j<4; j++){
        if(gamePole[enemys[i].point.y+shags[j].y][enemys[i].point.x+shags[j].x]<min){
            min=gamePole[enemys[i].point.y+shags[j].y][enemys[i].point.x+shags[j].x];
            enemys[i].dx=shags[j].x;
            enemys[i].dy=shags[j].y;
        }
    }
}
    for (uint8_t i=0; i<3; i++){
            gamePole[enemys[i].point.y][enemys[i].point.x]=0;
            enemys[i].point.x+=enemys[i].dx;
            enemys[i].point.y+=enemys[i].dy;
            gamePole[enemys[i].point.y][enemys[i].point.x]=254;
        
    }
}


void countDistance(){
for(uint8_t i=0; i<height; i++){
    for(uint8_t j=0; j<width; j++){
if(gamePole[j][i]<254){
    gamePole[j][i]=0;
}
    }
}
    gamePole[eatman.point.y][eatman.point.x]=1;
    points.push(eatman.point);
    step.push(1);
    while(!points.empty()){
    Point p = points.front();
    points.pop();
    uint8_t s=step.front();
    step.pop();
    for(uint8_t i=0; i<4; i++){
        if (gamePole[p.y+shags[i].y][p.x+shags[i].x]==0){
            points.push({p.x+shags[i].x,p.y+shags[i].y});
            step.push(s+1);
            gamePole[p.y+shags[i].y][p.x+shags[i].x]=s+1;
        }
    }
}
}

bool countShag(){
bufferShag++;
if (bufferShag==4){ bufferShag=0; return true;}
return false;
}

void drawEatman(){
displayClear();
for(uint8_t i=0; i<height; i++){
    for(uint8_t j=0; j<width; j++){
if(gamePole[j][i]==255){
    drawBox(j*4,i*4,4,4);
}
    }
}
drawBox(eatman.point.y*4+1+shag*eatman.dy,eatman.point.x*4+1+shag*eatman.dx,2,2);
for (uint8_t i=0; i<3; i++){
drawDisc(enemys[i].point.y*4+2+enemys[i].shag*enemys[i].dy,enemys[i].point.x*4+2+enemys[i].shag*enemys[i].dx,2);
}
printTextInPosition(10,10,currentScore);
printTextInPosition(90,10,getGameRecord());
displayDraw();
}

bool isGameOverEatman(){
    for(uint8_t i=0; i<3; i++){
        if(enemys[i].point.x==eatman.point.x && enemys[i].point.y==eatman.point.y){
            return true;
        }
    }
    return false;
}

void updateEnemyShag(){
for(uint8_t i=0; i<3; i++){
    enemys[i].shag=bufferShag;
}
}

void eatmanLoop(){     
if (GameOver) {setupGameOver(currentScore);}
procesSystemButtons();
rememberEatmanDirection();
if (timer(eatmanDelay,&eatmanTime)){return;}
if (countShag()){
    
if (canMovePlayer) {updateEatman();}   
GameOver=isGameOverEatman(); 
if(GameOver){return;}
countDistance();
updateEnemys();
GameOver=isGameOverEatman(); 
 if (GameOver) return;
updateEatmanDirection();
canMovePlayer=canMoveEatman();

}
if (!canMovePlayer) {shag=0;}
else{shag=bufferShag;}
updateEnemyShag();
drawEatman();
}