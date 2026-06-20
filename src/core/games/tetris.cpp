#include <stdint.h>
#include <iostream>
#include "../types.h"
#include "tetris.h"
#include "platform/buttons.h"
#include "platform/sounds.h"
#include "platform/memory.h"
#include "platform/display.h"
#include "platform/timer.h"
#include "platform/random.h"
#include "platform/writeInfo.h"
extern State state;
static uint8_t currentScore;
static unsigned long tetrisTime=0;
static bool falling=false;
static uint8_t fallLine;
static uint8_t tetrisScore;
static bool gameOver;
uint8_t tekFigure=3;
static int rotateShift=0;
static uint8_t scoreLines;
static bool isRotate;
static bool endFigurePath;
const static Point firstPositions[7][4]={
    {{1,2},{1,3},{1,4},{1,5}},
    {{1,3},{2,3},{2,4},{2,5}},
    {{2,3},{2,4},{2,5},{1,5}},
    {{1,4},{2,4},{1,5},{2,5}},
    {{2,3},{2,4},{1,4},{1,5}},
    {{1,4},{1,5},{1,6},{2,5}},
    {{1,4},{1,5},{2,5},{2,6}}
};
struct Figure figures[7]={
{1,1,'I', {} },
{2,1,'J', {} },
{1,1,'L', {} },
{0,1,'O', {} },
{1,1,'S', {} },
{3,1,'T', {} },
{2,1,'Z', {} } 
};

static bool pole[pole_width][pole_height];

void setupTetris(){
for (uint8_t i=0; i<pole_width; i++){
    for(uint8_t j=0; j<pole_height; j++){
        if(j==0 || j==(pole_width-1) || i==(pole_height-1)){pole[j][i]=1;}
        else pole[j][i]=0;
        }    
}
gameOver=false;
endFigurePath=false;
isRotate=false;
currentScore=0;
scoreLines=0;
tetrisScore=readFromMemory(TETRIS_SCORE_ADDR);
changeFigure();
}

void updateFigure(){
if (timer(tetris_delay,&tetrisTime)){
    if(canMoveDown()){
        for(uint8_t i=0; i<block_cols; i++){    
        figures[tekFigure].points[i].x++;
        }
    }
        else {
            endFigurePath=true;
            return;
        }
}

if (getButton()==LEFT){
    if (canMoveLeft()){
for (uint8_t i=0; i<block_cols; i++){

    figures[tekFigure].points[i].y-=1;
}
generateSound(moveFigure);
}
}
if (getButton()==RIGHT){
    if (canMoveRight()){
    for (uint8_t i=0; i<block_cols; i++){
    figures[tekFigure].points[i].y+=1;
    }
}
}  

if (getButton()==DOWN){
    if (canMoveDown()){
for (uint8_t i=0; i<block_cols; i++){

    figures[tekFigure].points[i].x+=1;
}
generateSound(moveDownFigure);
getTime(&tetrisTime);
}
}
if (getButton()==UP){
    if(canRotateFigure(figures[tekFigure],&rotateShift)){
        rotateFigure();
     generateSound(rotateFigures);
    }
}
}

void rotateFigure(){
    
    if (figures[tekFigure].name=='O'){return;}
    for(uint8_t i=0; i<block_cols; i++){
        if (i==figures[tekFigure].centerNumber){continue;}
        int t=figures[tekFigure].points[i].x;
        figures[tekFigure].points[i].x=figures[tekFigure].points[i].y-figures[tekFigure].points[figures[tekFigure].centerNumber].y+figures[tekFigure].points[figures[tekFigure].centerNumber].x;
        figures[tekFigure].points[i].y=-(t-figures[tekFigure].points[figures[tekFigure].centerNumber].x) + figures[tekFigure].points[figures[tekFigure].centerNumber].y;
        }
        for(uint8_t i=0; i<block_cols; i++){
           figures[tekFigure].points[i].y+=rotateShift; 
        }
        rotateShift=0;
}

bool canMoveDown(){
for (uint8_t i=0; i<block_cols; i++){
    if (pole[figures[tekFigure].points[i].y][figures[tekFigure].points[i].x+1]==1) {return false; }
}    
    return true;
}

bool canMoveRight(){
for (uint8_t i=0; i<block_cols; i++){
    if (pole[figures[tekFigure].points[i].y+1][figures[tekFigure].points[i].x]==1) {return false; }
}    
    return true;
}

bool canMoveLeft(){
for (uint8_t i=0; i<block_cols; i++){
    if (pole[figures[tekFigure].points[i].y-1][figures[tekFigure].points[i].x]==1) {return false; }
}    
    return true;
}

bool canRotateFigure(Figure figure,int* rotateShift){
isRotate=true;
    
       for(uint8_t i=0; i<block_cols; i++){
        if (i==figure.centerNumber){continue;}
        int t=figure.points[i].x;
        figure.points[i].x=figure.points[i].y-figure.points[figure.centerNumber].y+figure.points[figure.centerNumber].x;
        figure.points[i].y=-(t-figure.points[figure.centerNumber].x) + figure.points[figure.centerNumber].y;
        
}
for (uint8_t i=0; i<block_cols; i++){
if (pole[figure.points[i].y][figure.points[i].x]==1){isRotate=false;  break;        }
}
if (!isRotate){
    for(*rotateShift=-1; *rotateShift<=1; *rotateShift+=2){
       isRotate=true;
       for(uint8_t i=0; i<block_cols; i++){
       if(figure.points[i].y+*rotateShift<0 || figure.points[i].y+*rotateShift>pole_width-1){isRotate=false; break;} 
       if (pole[figure.points[i].y+*rotateShift][figure.points[i].x]==1){isRotate=false;  break; }
}
if (isRotate)return true;
    }
}
if (!isRotate && figure.name=='I'){
    for(*rotateShift=-2; *rotateShift<=2; *rotateShift+=4){
       isRotate=true;
       for(uint8_t i=0; i<block_cols; i++){
       if(figure.points[i].y+*rotateShift<0 || figure.points[i].y+*rotateShift>pole_width-1){isRotate=false; break;} 
       if (pole[figure.points[i].y+*rotateShift][figure.points[i].x]==1){isRotate=false;  break; }
}
if (isRotate)return true;
    }
}
if (!isRotate) return false;
return true;
}


void updatePole(){
if (endFigurePath){
generateSound(fixedFigure);
for(uint8_t i=0; i<block_cols; i++){
pole[figures[tekFigure].points[i].y][figures[tekFigure].points[i].x]=1;    
}
}
for(uint8_t i=1; i<pole_width-1; i++){
    for(uint8_t j=1; j<pole_height-1; j++){
if (pole[j][i]==0){break;}
if(j==pole_width-2){falling=true; fallLine=i; scoreLines++;
    for(uint8_t k=1; k<pole_width-1; k++){
pole[k][i]=0;
    }
}
    }
}
if(scoreLines!=0){
currentScore+=(1<<scoreLines);
generateSound(cleanLines);
scoreLines=0;
}
if(falling){
    for(uint8_t i=fallLine; i>=1; i--){
        for(uint8_t j=1; j<pole_height-1; j++){
            if(pole[j][i]==1){
                uint8_t k=0;
                while(pole[j][i+k+1]!=1){
                    k++;
                }
                pole[j][i]=0;
                pole[j][i+k]=1;
            }
        }
    }
    falling=false;
}



}


bool isGameOverTetris(){
    for (uint8_t i=0; i<block_cols; i++){
        if(pole[figures[tekFigure].points[i].y][figures[tekFigure].points[i].x+1]==1){generateSound(gameOverSound); return true;}
    }
    return false;
}

void changeFigure(){
    tekFigure=getRandom(0,6);

    for (uint8_t i=0; i<block_cols; i++){
    figures[tekFigure].points[i].x=firstPositions[tekFigure][i].x;
    figures[tekFigure].points[i].y=firstPositions[tekFigure][i].y;
}
endFigurePath=false;
}

void drawTetris(){
displayClear();
 for(uint8_t i=0; i<block_cols; i++){
    drawBox(figures[tekFigure].points[i].y*5,figures[tekFigure].points[i].x*5,5,5);
 }
 for(uint8_t i=0; i<pole_width; i++){
    for(uint8_t j=0; j<pole_height; j++){
    if(pole[i][j]==1){drawBox(i*5,j*5,5,5);}
    }
}
 printTextInPosition(10,0,currentScore);
 printTextInPosition(90,0,tetrisScore);
 displayDraw();
}

void tetrisLoop(){
if (!gameOver){
if (getButton()==POWER){state=MENU;}   
if (getButton()==SELECT){state=PAUSE;} 
updateFigure();
updatePole();
if(endFigurePath){changeFigure(); gameOver=isGameOverTetris();}
drawTetris();
}
 else { 
    if (state!=GAMEOVER) {generateSound(gameOverSound);}
    if (tryUpdateScore(currentScore,tetrisScore)){ writeInMemory(currentScore,TETRIS_SCORE_ADDR); tetrisScore = currentScore; }
  state=GAMEOVER; 
 } 
}


