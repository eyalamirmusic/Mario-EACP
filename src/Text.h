#pragma once

#include "header.h"
#include "IMG.h"

class Text
{
private:
    // ----- METHODS
    int getPos(int iChar);
    void checkExtra(int iChar);

public:
    Text();
    ~Text();

    void Draw(
        SDL_Renderer* rR, std::string sText, int X, int Y, int fontSizeToUse = 16);
    void Draw(SDL_Renderer* rR,
              std::string sText,
              int X,
              int Y,
              int fontSizeToUse,
              int iR,
              int iG,
              int iB);
    void DrawCenterX(SDL_Renderer* rR,
                     std::string sText,
                     int Y,
                     int fontSize = 16,
                     int iR = 255,
                     int iG = 255,
                     int iB = 255);
    void Draw(
        SDL_Renderer* rR, std::string sText, int X, int Y, int iWidth, int iHeight);
    void DrawWS(SDL_Renderer* rR,
                std::string sText,
                int X,
                int Y,
                int iR,
                int iG,
                int iB,
                int fontSizeToUse = 16);

    int getTextWidth(std::string sText, int fontSize = 16);

    // ----- SET FONT IMG
    void setFont(SDL_Renderer* rR, std::string fileName);

private:
    CIMG* FONT;

    SDL_Rect rCrop;
    SDL_Rect rRect;

    int fontSize;
    int extraLeft, nextExtraLeft;
};
