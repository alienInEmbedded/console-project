#include <fstream>
#include <stdint.h>
#include "platform/memory.h"
#include "../../core/types.h"
#include "../../core/system/game.h"
#include "../../core/system/menu.h"
const static uint8_t setupValue=0;
static int position;
static uint8_t records[gamesCount];
extern uint8_t gamePole[width][height];

void writeInMemory(uint8_t score){
records[getSelectedGame()]=score;
std::fstream file("save.bin",std::ios::binary|std::ios::in|std::ios::out);
file.seekp(getSelectedGame()*10);
file.write(
    (char*)&score,
    1
);
file.close();
}

uint8_t readFromMemory(uint8_t addr){
    std::ifstream file("save.bin",std::ios::binary);
    file.seekg(addr);
    uint8_t value;
    file.read(
        (char*)&value,
        1
    );
    file.close();
    return value;
}

void setupMemory(){
std::ifstream file("save.bin", std::ios::binary);
    if(!file.is_open())
    {
        file.close();
        std::ofstream create("save.bin", std::ios::binary);
        uint8_t zero = 0;
        for(uint8_t i=0; i<gamesCount*10; i+=10)
        {
        create.seekp(i);
        create.write((char*)&zero, 1);
        }
        position=gamesCount*10;

        for(uint8_t i=0; i<patternCols; i++){
                create.seekp(position);
                gameMapsPatterns[i]();
                create.write(reinterpret_cast<char*>(gamePole), sizeof(gamePole));
                position += mapSize;
            }
            create.close();
    }
    for(uint8_t i=0; i<gamesCount*10; i+=10){
        records[i/10]=readFromMemory(i);
    }
    
}


bool tryUpdateScore(uint8_t currentScore){
    if (currentScore>records[getSelectedGame()]) {return true;}
    else {return false;}
}

uint8_t getGameRecord(){
        return records[getSelectedGame()];
}

void loadMap(uint8_t number){
std::ifstream file("save.bin",std::ios::binary);
file.seekg(gamesCount*10+mapSize*number);
file.read(reinterpret_cast<char*>(gamePole), sizeof(gamePole));
file.close();
}

void saveMap(uint8_t number){
std::fstream file("save.bin",std::ios::binary|std::ios::in|std::ios::out);
file.seekp(gamesCount*10+(mapSize)*number);
file.write(reinterpret_cast<char*>(gamePole), sizeof(gamePole));   
file.close();
}