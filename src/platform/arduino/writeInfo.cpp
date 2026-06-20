#include <Arduino.h>
#include "platform/writeInfo.h"
void sendInfo(const char* info){
    Serial.println(info);
}
void sendInt(const char* name,int info){
    Serial.print(name);
    Serial.print("=");
    Serial.println(info);
}
void sendStr(const char* name, const char* info){
    Serial.print(name);
    delayMs(15);
    Serial.print("=");
    delayMs(15);
    Serial.print(info);
}
void delayMs(byte time){
    delay(time);
}
void stopConnection(){
    sendInfo("END");
}