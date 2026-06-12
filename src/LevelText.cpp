#include "LevelText.h"

LevelText::LevelText(int xPosToUse, int yPosToUse, std::string textToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
    text = textToUse;
}

void LevelText::setText(std::string textToUse)
{
    text = textToUse;
}

std::string LevelText::getText()
{
    return text;
}