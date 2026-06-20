#pragma once
#include <stdint.h>
#define buzzerPin 18
struct Sound{
    int duration;
    int frequency;
};
constexpr Sound buttonSound={50,2000};
constexpr Sound gameOverSound={300,400};
constexpr Sound eatSound={100,1500};
constexpr Sound platformHeatSound={50,500};
constexpr Sound wallHeatSound={300,400};
constexpr Sound rotateFigures={20,1200};
constexpr Sound moveFigure={15,800};
constexpr Sound moveDownFigure={10,600};
constexpr Sound fixedFigure={40,300};
constexpr Sound cleanLines={50,1000};

void buzzerInit();
void generateSound(Sound sound);
void audioCallback(void* userdata, uint8_t* stream,  int len);