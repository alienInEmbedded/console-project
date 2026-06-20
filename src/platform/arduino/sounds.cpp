#include <Arduino.h>
#include "platform/sounds.h"

//звуки для различных игровых ситуаций
void buzzerInit(){
    pinMode(buzzerPin, OUTPUT);
}




void generateSound(Sound sound){
tone(buzzerPin,sound.frequency,sound.duration);
}

void audioCallback(void* userdata, byte* stream,  int len){

}