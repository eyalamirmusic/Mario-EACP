#include "LevelText.h"

LevelText::LevelText(Vector2 posToUse, std::string textToUse)
    : pos(posToUse)
{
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