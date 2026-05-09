#ifndef __TYPES__
#define __TYPES__

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>
#include <vector>
#include <lvgl.h>

// Structures

struct SdlInput
{
    SDL_EventType event = SDL_EVENT_FIRST;
    int16_t       x = 0;
    int16_t       y = 0;
    int16_t       dx = 0;
    int16_t       dy = 0;
    bool          pressed = false;
};

struct Note
{
    std::string noteName;
    std::string content;
};

#endif
