#include "LevelText.h"

LevelText::LevelText(int xPosToUse, int yPosToUse, std::string textToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
    text = textToUse;
}

int LevelText::getXPos()
{
    return pos.x;
}

int LevelText::getYPos()
{
    return pos.y;
}

void LevelText::setText(std::string textToUse)
{
    text = textToUse;
}

std::string LevelText::getText()
{
    return text;
}