#include <stdint.h>
#include "debugFlappyBird.h"
#include "../flappyBird.h"
#include "../../../platform/writeInfo.h"
extern Pipe pipes[];
extern Bird bird;

void printFlappyBirdState(){
sendInt("bird.x",bird.x);
sendInt("pipes[0].y",pipes[0].y);
stopConnection();
}