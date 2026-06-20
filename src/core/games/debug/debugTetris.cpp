#include <stdint.h>
#include "debugTetris.h"
#include "../tetris.h"
#include "../../../platform/writeInfo.h"
extern Figure figures[];
extern uint8_t tekFigure;
void printTetrisState(){
sendInt("centerX",figures[tekFigure].points[figures[tekFigure].centerNumber].x);
sendInt("centerY",figures[tekFigure].points[figures[tekFigure].centerNumber].y);
stopConnection();  
}