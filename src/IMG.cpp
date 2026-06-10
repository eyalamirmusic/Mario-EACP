#include "IMG.h"
#include "Renderer.h"
#include "SDLCompat.h"
#include "SDL_image.h"
#include <ResEmbed/ResEmbed.h>

CIMG::CIMG() {}

CIMG::CIMG(std::string fileName, Renderer& renderer)
{
    setIMG(fileName, renderer);
}

CIMG::~CIMG()
{
    SDL_DestroyTexture(img);
}

void CIMG::applyTint(const Color& tint)
{
    SDL_SetTextureColorMod(img, tint.r, tint.g, tint.b);
    SDL_SetTextureAlphaMod(img, tint.a);
}

void CIMG::draw(Renderer& renderer, int xOffset, int yOffset, const Color& tint)
{
    rect.x = xOffset;
    rect.y = yOffset;

    applyTint(tint);
    auto dst = toSDL(rect);
    SDL_RenderCopy(&renderer.getSDL(), img, NULL, &dst);
}

void CIMG::draw(Renderer& renderer, int xOffset, int yOffset, bool rotate)
{
    rect.x = xOffset;
    rect.y = yOffset;

    applyTint({});
    auto dst = toSDL(rect);

    if (!rotate)
    {
        SDL_RenderCopy(&renderer.getSDL(), img, NULL, &dst);
    }
    else
    {
        SDL_RenderCopyEx(
            &renderer.getSDL(), img, NULL, &dst, 180.0, NULL, SDL_FLIP_VERTICAL);
    }
}

void CIMG::drawVert(Renderer& renderer, int xOffset, int yOffset)
{
    rect.x = xOffset;
    rect.y = yOffset;

    applyTint({});
    auto dst = toSDL(rect);
    SDL_RenderCopyEx(&renderer.getSDL(), img, NULL, &dst, 180.0, NULL, SDL_FLIP_HORIZONTAL);
}

void CIMG::draw(Renderer& renderer, Rect crop, Rect rect, const Color& tint)
{
    applyTint(tint);
    auto src = toSDL(crop);
    auto dst = toSDL(rect);
    SDL_RenderCopy(&renderer.getSDL(), img, &src, &dst);
}

void CIMG::setIMG(std::string fileName, Renderer& renderer)
{
    auto res = ResEmbed::get(fileName + ".png", "Images");
    SDL_Surface* loadedSurface =
        IMG_Load_RW(SDL_RWFromConstMem(res.asRaw(), res.getSize()), 1);
    SDL_SetColorKey(
        loadedSurface, SDL_TRUE, SDL_MapRGB(loadedSurface->format, 255, 0, 255));

    img = SDL_CreateTextureFromSurface(&renderer.getSDL(), loadedSurface);
    int width, height;

    SDL_QueryTexture(img, NULL, NULL, &width, &height);

    rect.x = 0;
    rect.y = 0;
    rect.w = width;
    rect.h = height;
    SDL_FreeSurface(loadedSurface);
}