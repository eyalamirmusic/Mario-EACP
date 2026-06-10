#include "Text.h"
#include "CFG.h"

/* ******************************************** */

void Text::Draw(
    SDL_Renderer& renderer, std::string text, int X, int Y, int fontSizeToUse)
{
    fontSize = fontSizeToUse;
    extraLeft = 0;
    nextExtraLeft = 0;

    for (unsigned int i = 0; i < text.size(); i++)
    {
        crop.x = getPos(text.at(i));

        rect.x = X + fontSizeToUse * i - extraLeft;
        rect.y = Y;
        rect.w = fontSizeToUse;
        rect.h = fontSizeToUse;
        FONT->Draw(renderer, crop, rect);
        extraLeft += nextExtraLeft;
        nextExtraLeft = 0;
    }
}

void Text::Draw(SDL_Renderer& renderer,
                std::string text,
                int X,
                int Y,
                int fontSizeToUse,
                int r,
                int g,
                int b)
{
    fontSize = fontSizeToUse;
    extraLeft = 0;
    nextExtraLeft = 0;

    for (unsigned int i = 0; i < text.size(); i++)
    {
        SDL_SetTextureColorMod(FONT->getIMG(), r, g, b);
        crop.x = getPos(text.at(i));

        rect.x = X + fontSizeToUse * i - extraLeft;
        rect.y = Y;
        rect.w = fontSizeToUse;
        rect.h = fontSizeToUse;
        FONT->Draw(renderer, crop, rect);
        extraLeft += nextExtraLeft;
        nextExtraLeft = 0;
        SDL_SetTextureColorMod(FONT->getIMG(), 255, 255, 255);
    }
}

void Text::DrawCenterX(SDL_Renderer& renderer,
                       std::string text,
                       int Y,
                       int fontSize,
                       int r,
                       int g,
                       int b)
{
    int X = CCFG::GAME_WIDTH / 2 - getTextWidth(text, fontSize) / 2;

    Draw(renderer, text, X, Y, fontSize, r, g, b);
}

void Text::Draw(
    SDL_Renderer& renderer, std::string text, int X, int Y, int width, int height)
{
    for (unsigned int i = 0; i < text.size(); i++)
    {
        crop.x = getPos(text.at(i));

        rect.x = X + width * i - extraLeft;
        rect.y = Y;
        rect.w = width;
        rect.h = height;
        FONT->Draw(renderer, crop, rect);
    }
}

void Text::DrawWS(SDL_Renderer& renderer,
                  std::string text,
                  int X,
                  int Y,
                  int r,
                  int g,
                  int b,
                  int fontSizeToUse)
{
    fontSize = fontSizeToUse;
    extraLeft = 0;
    nextExtraLeft = 0;

    for (unsigned int i = 0; i < text.size(); i++)
    {
        SDL_SetTextureColorMod(FONT->getIMG(), 0, 0, 0);
        crop.x = getPos(text.at(i));

        rect.x = X + fontSizeToUse * i - extraLeft - 1;
        rect.y = Y + 1;
        rect.w = fontSizeToUse;
        rect.h = fontSizeToUse;
        FONT->Draw(renderer, crop, rect);
        SDL_SetTextureColorMod(FONT->getIMG(), 255, 255, 255);
        rect.x = X + fontSizeToUse * i - extraLeft + 1;
        rect.y = Y - 1;
        FONT->Draw(renderer, crop, rect);
        extraLeft += nextExtraLeft;
        nextExtraLeft = 0;
    }
}

/* ******************************************** */

int Text::getTextWidth(std::string text, int fontSize)
{
    int output = text.size() * fontSize;
    nextExtraLeft = 0;

    for (unsigned int i = 0; i < text.size(); i++)
    {
        checkExtra(text.at(i));
    }

    output -= nextExtraLeft;

    return output;
}

int Text::getPos(int character)
{
    if (character >= 43 && character < 91)
    {
        checkExtra(character);
        return (character - 43) * crop.w + crop.w;
    }

    if (character >= 118 && character < 123)
    { // v w x y z
        return (character - 70) * crop.w + crop.w;
    }

    return 0;
}

/* ******************************************** */

void Text::checkExtra(int character)
{
    switch (character)
    {
        case 44:
        case 46:
        case 58:
        case 59:
            nextExtraLeft += 4 * fontSize / rect.w;
            break;
    }
}

/* ******************************************** */

void Text::setFont(SDL_Renderer& renderer, std::string fileName)
{
    FONT = new CIMG(fileName, renderer);
}