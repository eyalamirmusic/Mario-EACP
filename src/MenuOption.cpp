#include "MenuOption.h"

/* ******************************************** */

MenuOption::MenuOption(std::string textToUse, int xPosToUse, int yPosToUse)
{
    text = textToUse;
    xPos = xPosToUse;
    yPos = yPosToUse;
}

/* ******************************************** */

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
    return xPos;
}

int MenuOption::getYPos()
{
    return yPos;
}