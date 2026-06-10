#include "IMG.h"
#include "SDL_image.h"
#include <ResEmbed/ResEmbed.h>

/* ******************************************** */

CIMG::CIMG() {}

CIMG::CIMG(std::string fileName, SDL_Renderer& renderer)
{
    setIMG(fileName, renderer);
}

CIMG::~CIMG()
{
    SDL_DestroyTexture(img);
}

/* ******************************************** */

void CIMG::Draw(SDL_Renderer& renderer, int xOffset, int yOffset)
{
    rect.x = xOffset;
    rect.y = yOffset;

    SDL_RenderCopy(&renderer, img, NULL, &rect);
}

void CIMG::Draw(SDL_Renderer& renderer, int xOffset, int yOffset, bool rotate)
{
    rect.x = xOffset;
    rect.y = yOffset;

    if (!rotate)
    {
        SDL_RenderCopy(&renderer, img, NULL, &rect);
    }
    else
    {
        SDL_RenderCopyEx(
            &renderer, img, NULL, &rect, 180.0, NULL, SDL_FLIP_VERTICAL);
    }
}

void CIMG::DrawVert(SDL_Renderer& renderer, int xOffset, int yOffset)
{
    rect.x = xOffset;
    rect.y = yOffset;

    SDL_RenderCopyEx(&renderer, img, NULL, &rect, 180.0, NULL, SDL_FLIP_HORIZONTAL);
}

void CIMG::Draw(SDL_Renderer& renderer, SDL_Rect crop, SDL_Rect rect)
{
    SDL_RenderCopy(&renderer, img, &crop, &rect);
}

/* ******************************************** */

void CIMG::setIMG(std::string fileName, SDL_Renderer& renderer)
{
    auto res = ResEmbed::get(fileName + ".png", "Images");
    SDL_Surface* loadedSurface =
        IMG_Load_RW(SDL_RWFromConstMem(res.asRaw(), res.getSize()), 1);
    SDL_SetColorKey(
        loadedSurface, SDL_TRUE, SDL_MapRGB(loadedSurface->format, 255, 0, 255));

    img = SDL_CreateTextureFromSurface(&renderer, loadedSurface);
    int width, height;

    SDL_QueryTexture(img, NULL, NULL, &width, &height);

    rect.x = 0;
    rect.y = 0;
    rect.w = width;
    rect.h = height;
    SDL_FreeSurface(loadedSurface);
}

SDL_Texture* CIMG::getIMG()
{
    return img;
}

SDL_Rect CIMG::getRect()
{
    return rect;
}