#include <stdint.h>
#include "debugEatman.h"
#include "../eatman.h"
#include "../../../platform/writeInfo.h"
extern struct Eatman eatman;
void printEatmanState(){
    sendInt("eatman.dx",eatman.dx);
    sendInt("eatman.dy",eatman.dy);
    sendInt("eatman.point.x",eatman.point.x);
    sendInt("eatman.point.y",eatman.point.y);
    sendInfo("END");
}