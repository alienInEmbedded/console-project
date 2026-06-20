#include <cstdlib>
#include <ctime>
#include "platform/random.h"
int getRandom(int min, int max){
 return rand() % (max - min) + min;
}
void randomInit(){
srand(time(nullptr));    
}