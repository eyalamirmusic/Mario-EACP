#pragma once

#include "Geometry.h"
#include <SDL.h>

// Temporary bridge while SDL is still the backend: converts Mario-owned
// geometry at the remaining SDL call sites. Removed with the EACP cutover.
inline SDL_Rect toSDL(const Rect& r)
{
    return {r.x, r.y, r.w, r.h};
}
