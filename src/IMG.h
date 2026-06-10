#pragma once

#include "Geometry.h"
#include "header.h"

class CIMG
{
public:
    CIMG();
    CIMG(std::string fileName, SDL_Renderer& renderer);
    ~CIMG();

    void draw(SDL_Renderer& renderer, int xOffset, int yOffset,
              const Color& tint = {});
    void draw(SDL_Renderer& renderer, int xOffset, int yOffset, bool roate);
    void drawVert(SDL_Renderer& renderer, int xOffset, int yOffset);
    void draw(SDL_Renderer& renderer, Rect crop, Rect rect,
              const Color& tint = {});

    /* ----- get & set ----- */
    void setIMG(std::string fileName, SDL_Renderer& renderer);

private:
    void applyTint(const Color& tint);

    SDL_Texture* img;
    Rect rect;
};
