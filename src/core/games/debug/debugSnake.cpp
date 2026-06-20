#include <stdint.h>
#include "debugSnake.h"
#include "../snake.h"
#include "../../../platform/writeInfo.h"
extern uint8_t foodX,foodY;


void printSnakeState(){
sendInt("foodX",foodX);
sendInt("foodY",foodY);
stopConnection();
}