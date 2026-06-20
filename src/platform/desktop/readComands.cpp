#include <iostream>
#include <fstream>
#include <string>
#include "platform/readComands.h"
static std::string comand;
bool haveComand(){
    std::ifstream file("comands.txt");
    std::getline(file,comand);
   setupReader();
    if(!comand.empty())return true;
    else return false;

}
const char* getComand(){
return comand.c_str();
}
void setupReader(){
    std::ofstream file2("comands.txt");
    file2.close();
}