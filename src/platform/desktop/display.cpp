#include <SDL.h>
#include <SDL_render.h>
#include <stdint.h>
#include <SDL_ttf.h>
#include "../display.h"
#define display_width 128
#define display_height 64
static bool displayPower=true;
#define scale 4
static SDL_Renderer* renderer;
static TTF_Font* font;
static SDL_Window* window;
const static SDL_Color backgroundColor= {0, 0, 255, 255};
const static SDL_Color drawColor={255, 255, 255, 255};
SDL_Rect rect; 
SDL_Rect container;
void displayClear(){
SDL_SetRenderDrawColor(
            renderer,
            backgroundColor.r,
            backgroundColor.g,
            backgroundColor.b,
            backgroundColor.a

        );

        SDL_RenderClear(renderer);
}
void displayDraw(){
SDL_RenderPresent(renderer);
}

void drawBox(int a,int b,int c,int d){
SDL_SetRenderDrawColor(
            renderer,
            255,
            255,
            255,
            255
        );
        
rect.x = a*scale;
rect.y = b*scale;
rect.w = c*scale;
rect.h = d*scale;    
SDL_RenderFillRect(
    renderer,
    &rect
);
}

void printTextInPosition(int a,int b,const char* text){
  
SDL_Surface* surface=TTF_RenderText_Blended(font,text,drawColor);
SDL_Texture* texture =
SDL_CreateTextureFromSurface(
    renderer,
    surface
); 
container.x=a*scale;
container.y=b*scale;
container.w=(surface->w)*scale;
container.h=(surface->h)*scale;
SDL_RenderCopy(
    renderer,
    texture,
    nullptr,
    &container
);
SDL_FreeSurface(surface);
SDL_DestroyTexture(texture);
}

void printTextInPosition(int a,int b,int text){
  char buf[12];
    itoa(text,buf,10);
    printTextInPosition(a,b,buf);
}

void printTextInPosition(int a, int b, uint8_t text){
printTextInPosition(a,b,(int)text);
}

void drawDisc(float a,float b, int r){
    SDL_SetRenderDrawColor(
    renderer,
    drawColor.r,
    drawColor.g,
    drawColor.b,
    drawColor.a
);
for(int x=-r*scale; x<=r*scale; x++){
    for (int y=-r*scale; y<=r*scale; y++){
        if (x*x+y*y<=r*r*scale*scale){
            SDL_RenderDrawPoint(
                renderer,
                a*scale+x,
                b*scale+y
            );
        }
    }
}
}

void displayInit(){
    SDL_Init(SDL_INIT_VIDEO);
         window = SDL_CreateWindow(
        "Simulator Test",
        SDL_WINDOWPOS_CENTERED,

        SDL_WINDOWPOS_CENTERED,
        display_width*scale,
        display_height*scale,
        SDL_WINDOW_SHOWN
    );
    
renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_ACCELERATED
        );
        TTF_Init();
        font =TTF_OpenFont(
            "fonts/ARIAL.TTF",
            12
        );

        if(font == nullptr)
{
    printf("Font error: %s\n", TTF_GetError());
}
}
void displayShutdown() {
if(font)
{
    TTF_CloseFont(font);
}

TTF_Quit();

SDL_DestroyRenderer(renderer);
SDL_DestroyWindow(window);

SDL_Quit();
}
void displayVoid(){
if (!displayPower) {displayClear(); displayDraw(); }
}

void changeDisplayPower(){
displayPower=!displayPower;    
}

void setDrawSpeed(){
    SDL_Delay(16);
}

bool getDisplayPower(){
    return displayPower;
}

void drawFrame(int a, int b, int c, int d){
    SDL_Rect rect = {a*scale, b*scale, c*scale, d*scale};
SDL_RenderDrawRect(renderer, &rect);
}