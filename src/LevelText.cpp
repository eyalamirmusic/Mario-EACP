#include "LevelText.h"

/* ******************************************** */

LevelText::LevelText(int xPosToUse, int yPosToUse, std::string textToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;
    text = textToUse;
}

/* ******************************************** */

int LevelText::getXPos()
{
    return xPos;
}

int LevelText::getYPos()
{
    return yPos;
}

void LevelText::setText(std::string textToUse)
{
    text = textToUse;
}

std::string LevelText::getText()
{
    return text;
}