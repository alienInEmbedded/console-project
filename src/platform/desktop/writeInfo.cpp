#include <thread>
#include <chrono>
#include <fstream>
#include "platform/writeInfo.h"
void sendInfo(const char* info){
    std::ofstream file("info.txt",std::ios::app);
    file<<info<<"\n";
}
void sendInt(const char* name,int info){
std::ofstream file("info.txt", std::ios::app);
file<<name<<"="<<info<<"\n";
}
void sendStr(const char* name,const char* info){
std::ofstream file("info.txt", std::ios::app);
file<<name<<"="<<info<<"\n";
}
void delayMs(uint8_t time){
std::this_thread::sleep_for(std::chrono::milliseconds(time));
}
void stopConnection(){
    sendInfo("END");
}