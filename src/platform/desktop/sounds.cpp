#include "platform/sounds.h"
#include <iostream>
#include <SDL.h>
static bool playing;
static uint16_t frequency;
static uint32_t samplesLeft;
static SDL_AudioDeviceID device;

void buzzerInit(){
SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);    
SDL_AudioSpec spec{};
spec.freq = 44100;
spec.format = AUDIO_F32SYS;
spec.channels = 1;
spec.samples = 1024;
spec.callback = audioCallback;
device = SDL_OpenAudioDevice(
    nullptr,
    0,
    &spec,
    nullptr,
    0
);

SDL_PauseAudioDevice(device, 0);

}






void generateSound(Sound sound)
{
    frequency = sound.frequency;

    samplesLeft =
        (44100 * sound.duration) / 1000;

    playing = true;
}


void audioCallback(void* userdata, uint8_t* stream,  int len)
{
static bool once = true;

if(once)
{
    std::cout << "callback\n";
    once = false;
}
    float* buffer = (float*)stream;

    int samples = len / sizeof(float);

    static int phase = 0;

    for(int i = 0; i < samples; i++)
    {
        if(!playing)
        {
            buffer[i] = 0;
            continue;
        }
        int period = 44100 / frequency;

        if((phase % period) < (period / 2))
        {
            buffer[i] = 0.25f;
        }
        else
        {
            buffer[i] = -0.25f;
        }
        phase++;
        samplesLeft--;
        if(samplesLeft == 0)
        {
            playing = false;
        }
    }
}