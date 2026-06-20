#include <Arduino.h>
#include "platform/readComands.h"
static String comand;
bool haveComand(){
return Serial.available();

}
const char* getComand(){
comand=Serial.readStringUntil('\n');
return comand.c_str();
}
void setupReader(){
    
}