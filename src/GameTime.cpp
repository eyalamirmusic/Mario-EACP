#include "GameTime.h"
#include <SDL.h>

unsigned int GameTime::ticks()
{
    return SDL_GetTicks();
}

void GameTime::advance(unsigned int) {}
