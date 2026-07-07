#include <Arduino.h>
#include "../../core/system/menu.h"
#include "../../core/system/game.h"
#include "../../core/types.h"
#include "platform/memory.h"
#include <EEPROM.h>
extern uint8_t gamePole[width][height];
static uint8_t records[gamesCount];
static int position;
//хранение и запись рекордов
byte readFromMemory(byte addr){
return EEPROM.read(addr);
}

void writeInMemory(byte score){
records[getSelectedGame()]=score;
EEPROM.write(getSelectedGame()*10,score);
EEPROM.commit();
}
void setupMemory() {
    EEPROM.begin(5000);
    if (EEPROM.read(INIT_ADDR) != MAGIC) {
        for(byte i=0; i<gamesCount*10; i+=10){
        EEPROM.put(i, 0); }
        position=gamesCount*10;
            for(uint8_t i=0; i<patternCols; i++){
                gameMapsPatterns[i]();
                EEPROM.put(position,gamePole);
                position += mapSize;

            }
        EEPROM.write(INIT_ADDR, MAGIC);
        EEPROM.commit();
    }
    for(byte i=0; i<gamesCount*10; i+=10){
        records[i/10]=readFromMemory(i);
    }
}

bool tryUpdateScore(byte currentScore){
    if (currentScore>records[getSelectedGame()]) {return true;}
    else {return false;}
}

byte getGameRecord(){
    return records[getSelectedGame()];
}

void loadMap(uint8_t number){
EEPROM.get(gamesCount*10+(mapSize)*number, gamePole);
}

void saveMap(uint8_t number){
EEPROM.put(gamesCount*10+(mapSize)*number,gamePole);
}