#include "mapEditor.h"
#include "../types.h"
#include "platform/buttons.h"
#include "platform/display.h"
#include "platform/memory.h"
#include "menu.h"
#include "game.h"
extern uint8_t gamePole[width][height];
extern State state;
void changeBlock(){
Point currentPoint=getDrawPosition();
if(currentPoint.x < 0 || currentPoint.y < 0 || currentPoint.x >= height || currentPoint.y >= width) return;
if(currentPoint.x==0 || currentPoint.y==0 || currentPoint.x==height-1 || currentPoint.y==width-1) return;
if (getTypeOfBlock()==CURSOR){return;}
gamePole[currentPoint.y][currentPoint.x]=getTypeOfBlock();
}

void setupMapEditor(){
loadMap(games[getSelectedGame()].maps[0]);
}

void drawMapEditor(){
         displayClear();
      for(uint8_t i=0; i<height; i++){
    for(uint8_t j=0; j<width; j++){
if(gamePole[j][i]==255){
    drawBox(j*4,i*4,4,4);
}
    }
}
Point drawPoint=getDrawPosition();
drawFrame(drawPoint.y*4,drawPoint.x*4,4,4);
displayDraw();
}

void mapEditorLoop(){
updateEditor();
if(getButton()==POWER){saveMap(games[getSelectedGame()].maps[0]); state=MENU; }
changeBlock();
drawMapEditor();
}