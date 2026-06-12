#pragma once

#include "Point.h"
#include <string>

class MenuOption
{
public:
    MenuOption(std::string textToUse, int xPosToUse, int yPosToUse);

    std::string getText();
    void setText(std::string textToUse);

    int getXPos();
    int getYPos();

    Vector2 getPos() const { return pos; }
    void setPos(Vector2 posToUse) { pos = posToUse; }

private:
    std::string text;
    Vector2 pos;
};
