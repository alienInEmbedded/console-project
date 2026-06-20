#include <fstream>
#include <stdint.h>
#include "platform/memory.h"
const static uint8_t setupValue=0;
void writeInMemory(uint8_t score,uint8_t addr){
std::ofstream file(
    "save.bin",
    std::ios::binary
);
file.seekp(addr);
file.write(
    (char*)&score,
    1
);
file.close();
}

void setupMemory(){
std::ifstream file("save.bin", std::ios::binary);

    if(!file.is_open())
    {
        std::ofstream create("save.bin", std::ios::binary);

        uint8_t zero = 0;

        create.seekp(SNAKE_SCORE_ADDR);
        create.write((char*)&zero, 1);

        create.seekp(PONG_SCORE_ADDR);
        create.write((char*)&zero, 1);

        create.seekp(FLAPPY_BIRD_SCORE_ADDR);
        create.write((char*)&zero, 1);
    }
}


bool tryUpdateScore(uint8_t currentScore,uint8_t score){
    if (currentScore>score) {return true;}
    else {return false;}
}

uint8_t readFromMemory(uint8_t addr){
    std::ifstream file(
        "save.bin",
        std::ios::binary
    );
    file.seekg(addr);
    uint8_t value;
    file.read(
        (char*)&value,
        1
    );
    file.close();
    return value;
}