#pragma once

#include "header.h"
#include "IMG.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

class Text
{
private:
    // ----- METHODS
    int getPos(int character);
    void checkExtra(int character);

public:
    void Draw(SDL_Renderer& renderer,
              std::string text,
              int X,
              int Y,
              int fontSizeToUse = 16);
    void Draw(SDL_Renderer& renderer,
              std::string text,
              int X,
              int Y,
              int fontSizeToUse,
              int r,
              int g,
              int b);
    void DrawCenterX(SDL_Renderer& renderer,
                     std::string text,
                     int Y,
                     int fontSize = 16,
                     int r = 255,
                     int g = 255,
                     int b = 255);
    void Draw(SDL_Renderer& renderer,
              std::string text,
              int X,
              int Y,
              int width,
              int height);
    void DrawWS(SDL_Renderer& renderer,
                std::string text,
                int X,
                int Y,
                int r,
                int g,
                int b,
                int fontSizeToUse = 16);

    int getTextWidth(std::string text, int fontSize = 16);

    // ----- SET FONT IMG
    void setFont(SDL_Renderer& renderer, std::string fileName);

private:
    EA::OwningPointer<CIMG> FONT;

    SDL_Rect crop {0, 0, 8, 8};
    SDL_Rect rect {0, 0, 16, 16};

    int fontSize = 16;
    int extraLeft = 0, nextExtraLeft = 0;
};
