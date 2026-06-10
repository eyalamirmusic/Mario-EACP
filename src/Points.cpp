/************************
 * @author £ukasz Jakowski
 * @since  20.04.2014 14:32
 * 
 ************************/

#include "Points.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

Points::Points(int iXPosToUse, int iYPosToUse, std::string sTextToUse)
{
    iXPos = iXPosToUse;
    iYPos = iYPosToUse;
    sText = sTextToUse;
    iYLEFT = 96;

    iW = 8;
    iH = 16;

    bDelete = false;
}

Points::Points(
    int iXPosToUse, int iYPosToUse, std::string sTextToUse, int iWToUse, int iHToUse)
{
    iXPos = iXPosToUse;
    iYPos = iYPosToUse;
    sText = sTextToUse;
    iYLEFT = 96;

    iW = iWToUse;
    iH = iHToUse;

    bDelete = false;
}

Points::~Points() {}

/* ******************************************** */

void Points::Update()
{
    if (iYLEFT > 0)
    {
        iYPos -= 2;
        iYLEFT -= 2;
    }
    else
    {
        bDelete = true;
    }
}

void Points::Draw(SDL_Renderer* rR)
{
    CCFG::getText()->Draw(
        rR, sText, iXPos + (int) CCore::getMap()->getXPos(), iYPos, iW, iH);
}

/* ******************************************** */

bool Points::getDelete()
{
    return bDelete;
}