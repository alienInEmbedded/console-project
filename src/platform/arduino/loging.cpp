#include "Arduino.h"
#include "platform/loging.h"

void logPrint(const char* str){
    Serial.println(str);
}