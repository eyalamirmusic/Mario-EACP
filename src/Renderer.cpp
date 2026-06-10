#include "Renderer.h"
#include "SDLCompat.h"

Renderer::Renderer(SDL_Renderer& backend): sdl(&backend) {}

void Renderer::setColor(const Color& color)
{
    SDL_SetRenderDrawBlendMode(
        sdl, color.a < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(sdl, color.r, color.g, color.b, color.a);
}

void Renderer::fillRect(const Rect& rect, const Color& color)
{
    setColor(color);
    auto sdlRect = toSDL(rect);
    SDL_RenderFillRect(sdl, &sdlRect);
}

void Renderer::drawRect(const Rect& rect, const Color& color)
{
    setColor(color);
    auto sdlRect = toSDL(rect);
    SDL_RenderDrawRect(sdl, &sdlRect);
}

void Renderer::drawLineH(int x, int y, int length, const Color& color)
{
    setColor(color);
    SDL_RenderDrawLine(sdl, x, y, x + length, y);
}

void Renderer::drawLineV(int x, int y, int length, const Color& color)
{
    setColor(color);
    SDL_RenderDrawLine(sdl, x, y, x, y + length);
}

SDL_Renderer& Renderer::getSDL()
{
    return *sdl;
}
