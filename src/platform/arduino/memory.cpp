#include <Arduino.h>

#include "platform/memory.h"
#include <EEPROM.h>
//хранение и запись рекордов
byte readFromMemory(byte addr){
return EEPROM.read(addr);
}
void writeInMemory(byte score ,byte addr){
EEPROM.write(addr,score);
EEPROM.commit();
}
void setupMemory() {
    EEPROM.begin(512);
    if (EEPROM.read(INIT_ADDR) != MAGIC) {
        EEPROM.put(0, 0);
        EEPROM.put(10,0);
        EEPROM.put(20,0);
        EEPROM.write(INIT_ADDR, MAGIC);
        EEPROM.commit();
    }
}
bool tryUpdateScore(byte currentScore,byte score){
    if (currentScore>score) {return true;}
    else {return false;}
}