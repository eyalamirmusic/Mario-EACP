#pragma once

// Millisecond clock all gameplay animations compare against. Backed by
// SDL_GetTicks while SDL drives the loop; after the EACP cutover it advances
// with fixed logic ticks so animation stays locked to game speed at any
// display refresh rate.
class GameTime
{
public:
    static unsigned int ticks();
    static void advance(unsigned int ms);
};
