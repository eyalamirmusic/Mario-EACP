#pragma once

// Millisecond clock all gameplay animations compare against. Advances with
// fixed logic ticks (CCore::tick) so animation stays locked to game speed at
// any display refresh rate.
class GameTime
{
public:
    static unsigned int ticks();
    static void advance(unsigned int ms);
};
