#include "platform/random.h"
#include <Arduino.h>
int getRandom(int min, int max){
    return random(min,max);
}
void randomInit(){
     randomSeed(analogRead(A0));
}