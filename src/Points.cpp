/************************
 * @author �ukasz Jakowski
 * @since  20.04.2014 14:32
 * 
 ************************/

#include "Points.h"
#include "CFG.h"
#include "Core.h"

Points::Points(int xPosToUse, int yPosToUse, std::string textToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
    text = textToUse;
}

Points::Points(
    int xPosToUse, int yPosToUse, std::string textToUse, int wToUse, int hToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
    text = textToUse;

    w = wToUse;
    h = hToUse;
}

void Points::update()
{
    if (yleft > 0)
    {
        pos.y -= 2;
        yleft -= 2;
    }
    else
    {
        shouldDelete = true;
    }
}

void Points::draw(Renderer& renderer)
{
    Game::getText().draw(
        renderer, text, pos.x + (int) CCore::getMap().getPos().x, pos.y, w, h);
}

bool Points::getDelete()
{
    return shouldDelete;
}