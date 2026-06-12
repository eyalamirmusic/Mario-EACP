#include "MenuOption.h"

MenuOption::MenuOption(std::string textToUse, int xPosToUse, int yPosToUse)
{
    text = textToUse;
    pos.x = xPosToUse;
    pos.y = yPosToUse;
}

std::string MenuOption::getText()
{
    return text;
}

void MenuOption::setText(std::string textToUse)
{
    text = textToUse;
}

int MenuOption::getXPos()
{
    return pos.x;
}

int MenuOption::getYPos()
{
    return pos.y;
}