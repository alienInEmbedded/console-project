#include <stdint.h>
#include "debugPong.h"
#include "../pong.h"
#include "../../../platform/writeInfo.h"
extern Ball ball;

void printPongState(){
sendInt("ball.x",ball.x);
sendInt("ball.y",ball.y);
stopConnection();
}