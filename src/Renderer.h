#pragma once

#include "Geometry.h"

struct SDL_Renderer;

// Mario-owned drawing seam: all primitive drawing goes through here so the
// backend can be swapped without touching game code. Blending is implied by
// the color's alpha.
class Renderer
{
public:
    explicit Renderer(SDL_Renderer& backend);

    void fillRect(const Rect& rect, const Color& color);

    // 1px outline
    void drawRect(const Rect& rect, const Color& color);

    void drawLineH(int x, int y, int length, const Color& color);
    void drawLineV(int x, int y, int length, const Color& color);

    SDL_Renderer& getSDL();

private:
    void setColor(const Color& color);

    SDL_Renderer* sdl = nullptr;
};
