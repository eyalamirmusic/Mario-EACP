#pragma once

#include "header.h"

class CIMG
{
public:
    CIMG();
    CIMG(std::string fileName, SDL_Renderer* rR);
    ~CIMG();

    void Draw(SDL_Renderer* rR, int iXOffset, int iYOffset);
    void Draw(SDL_Renderer* rR, int iXOffset, int iYOffset, bool bRoate);
    void DrawVert(SDL_Renderer* rR, int iXOffset, int iYOffset);
    void Draw(SDL_Renderer* rR, SDL_Rect rCrop, SDL_Rect rRect);

    /* ----- get & set ----- */
    SDL_Texture* getIMG();
    void setIMG(std::string fileName, SDL_Renderer* rR);
    SDL_Rect getRect();

private:
    SDL_Texture* tIMG;
    SDL_Rect rRect;
};
