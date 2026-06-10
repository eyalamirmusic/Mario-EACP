#pragma once

#include "Geometry.h"
#include "header.h"

struct SDL_Texture;

class CIMG
{
public:
    CIMG();
    CIMG(std::string fileName, Renderer& renderer);
    ~CIMG();

    void draw(Renderer& renderer, int xOffset, int yOffset,
              const Color& tint = {});
    void draw(Renderer& renderer, int xOffset, int yOffset, bool roate);
    void drawVert(Renderer& renderer, int xOffset, int yOffset);
    void draw(Renderer& renderer, Rect crop, Rect rect,
              const Color& tint = {});

    /* ----- get & set ----- */
    void setIMG(std::string fileName, Renderer& renderer);

private:
    void applyTint(const Color& tint);

    SDL_Texture* img;
    Rect rect;
};
