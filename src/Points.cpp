/************************
 * @author �ukasz Jakowski
 * @since  20.04.2014 14:32
 * 
 ************************/

#include "Points.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

Points::Points(int xPosToUse, int yPosToUse, std::string textToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;
    text = textToUse;
}

Points::Points(
    int xPosToUse, int yPosToUse, std::string textToUse, int wToUse, int hToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;
    text = textToUse;

    w = wToUse;
    h = hToUse;
}

/* ******************************************** */

void Points::Update()
{
    if (yleft > 0)
    {
        yPos -= 2;
        yleft -= 2;
    }
    else
    {
        shouldDelete = true;
    }
}

void Points::Draw(SDL_Renderer& renderer)
{
    CCFG::getText().Draw(
        renderer, text, xPos + (int) CCore::getMap().getXPos(), yPos, w, h);
}

/* ******************************************** */

bool Points::getDelete()
{
    return shouldDelete;
}