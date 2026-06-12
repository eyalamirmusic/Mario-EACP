#include "Text.h"
#include "CFG.h"

void Text::draw(
    Renderer& renderer, std::string text, int X, int Y, int fontSizeToUse)
{
    draw(renderer, text, X, Y, fontSizeToUse, 255, 255, 255);
}

void Text::draw(Renderer& renderer,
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

    for (int i = 0; i < (int) text.size(); i++)
    {
        crop.x = getPos(text.at(i));

        rect.x = X + fontSizeToUse * i - extraLeft;
        rect.y = Y;
        rect.w = fontSizeToUse;
        rect.h = fontSizeToUse;
        FONT->draw(renderer, crop, rect, {r, g, b, 255});
        extraLeft += nextExtraLeft;
        nextExtraLeft = 0;
    }
}

void Text::drawCenterX(Renderer& renderer,
                       std::string text,
                       int Y,
                       int fontSizeToUse,
                       int r,
                       int g,
                       int b)
{
    int X =
        Game::getGameState().gameWidth / 2 - getTextWidth(text, fontSizeToUse) / 2;

    draw(renderer, text, X, Y, fontSizeToUse, r, g, b);
}

void Text::draw(
    Renderer& renderer, std::string text, int X, int Y, int width, int height)
{
    for (int i = 0; i < (int) text.size(); i++)
    {
        crop.x = getPos(text.at(i));

        rect.x = X + width * i - extraLeft;
        rect.y = Y;
        rect.w = width;
        rect.h = height;
        FONT->draw(renderer, crop, rect);
    }
}

void Text::drawWS(Renderer& renderer,
                  std::string text,
                  int X,
                  int Y,
                  int,
                  int,
                  int,
                  int fontSizeToUse)
{
    fontSize = fontSizeToUse;
    extraLeft = 0;
    nextExtraLeft = 0;

    for (int i = 0; i < (int) text.size(); i++)
    {
        crop.x = getPos(text.at(i));

        rect.x = X + fontSizeToUse * i - extraLeft - 1;
        rect.y = Y + 1;
        rect.w = fontSizeToUse;
        rect.h = fontSizeToUse;
        FONT->draw(renderer, crop, rect, Colors::Black);
        rect.x = X + fontSizeToUse * i - extraLeft + 1;
        rect.y = Y - 1;
        FONT->draw(renderer, crop, rect);
        extraLeft += nextExtraLeft;
        nextExtraLeft = 0;
    }
}

int Text::getTextWidth(std::string text, int fontSizeToUse)
{
    int output = (int) (text.size() * fontSizeToUse);
    nextExtraLeft = 0;

    for (char c: text)
    {
        checkExtra(c);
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

void Text::setFont(Renderer& renderer, std::string fileName)
{
    FONT = new CIMG(fileName, renderer);
}