#include "GameTime.h"

namespace
{
unsigned int currentTicks = 0;
}

unsigned int GameTime::ticks()
{
    return currentTicks;
}

void GameTime::advance(unsigned int ms)
{
    currentTicks += ms;
}
