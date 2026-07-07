#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "platform/display.h"
#include "platform/buttons.h"
#define display_sda 21
#define display_scl 22

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0,U8X8_PIN_NONE);
static bool displayPower=true; 

void displayClear(){
    u8g2.clearBuffer();
}
void displayDraw(){
    u8g2.sendBuffer();
}
void drawBox(int a, int b, int c, int d){
    u8g2.drawBox(a, b,c, d);
}
void printTextInPosition(int a,int b,const char* text){
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawStr(a, b,text);
}
void drawDisc(float a, float b, int r){
  u8g2.drawDisc(a, b, r);
}
void printTextInPosition(int a, int b, int text){
    char buf[12];
    itoa(text,buf,10);
    printTextInPosition(a,b,buf);
}
void printTextInPosition(int a, int b, uint8_t text){
    printTextInPosition(a,b,(int)text);
}
void displayInit(){
   Wire.begin(display_sda, display_scl);
    u8g2.begin();

}
void displayShutdown(){
    
}
void displayVoid(){
u8g2.setPowerSave(!displayPower);
}
void changeDisplayPower(){
    displayPower=!displayPower;
}
void setDrawSpeed(){
    
}

bool getDisplayPower(){
    return displayPower;
}
void drawFrame(int a,int b, int c, int d){
    u8g2.drawFrame(a, b, c, d);
}