#include "MenuOption.h"

/* ******************************************** */

MenuOption::MenuOption(std::string sTextToUse, int iXPosToUse, int iYPosToUse)
{
    sText = sTextToUse;
    iXPos = iXPosToUse;
    iYPos = iYPosToUse;
}

MenuOption::~MenuOption() {}

/* ******************************************** */

std::string MenuOption::getText()
{
    return sText;
}

void MenuOption::setText(std::string sTextToUse)
{
    sText = sTextToUse;
}

int MenuOption::getXPos()
{
    return iXPos;
}

int MenuOption::getYPos()
{
    return iYPos;
}