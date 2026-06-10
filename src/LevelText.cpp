#include "LevelText.h"

/* ******************************************** */

LevelText::LevelText(int iXPosToUse, int iYPosToUse, std::string sTextToUse)
{
    iXPos = iXPosToUse;
    iYPos = iYPosToUse;
    sText = sTextToUse;
}

LevelText::~LevelText() {}

/* ******************************************** */

int LevelText::getXPos()
{
    return iXPos;
}

int LevelText::getYPos()
{
    return iYPos;
}

void LevelText::setText(std::string sTextToUse)
{
    sText = sTextToUse;
}

std::string LevelText::getText()
{
    return sText;
}