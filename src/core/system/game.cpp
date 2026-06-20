#include <stdint.h>
#include "game.h"
#include "../games/debug/debugFlappyBird.h"
#include "../games/debug/debugPong.h"
#include "../games/debug/debugSnake.h"
#include "../games/debug/debugTetris.h"
#include "../games/debug/debugEatman.h"
#include "../games/flappyBird.h"
#include "../games/pong.h"
#include "../games/snake.h"
#include "../games/tetris.h"
#include "../games/eatman.h"


// масив игр и их главных функций
Game games[] = {
  {"Snake     ", setupSnake, snakeLoop,printSnakeState,700},
  {"Pong      ", setupPong, pongLoop,printPongState,500},
  {"flappyBird", setupFlappyBird,flappyBirdLoop,printFlappyBirdState,500},
  {"Tetris    ",setupTetris,tetrisLoop,printTetrisState,1000}
};

const uint8_t gamesCount = sizeof(games)/sizeof(games[0]);