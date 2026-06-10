/************************
 * @author �ukasz Jakowski
 * @since  20.04.2014 14:32
 * 
 ************************/

#include "Coin.h"
#include "Core.h"

/* ******************************************** */

Coin::Coin(int xPosToUse, int yPosToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;
}

/* ******************************************** */

void Coin::update()
{
    if (left > 0)
    {
        left -= 5;
        yPos = yPos + (top ? -5 : 5);

        ++stepID;
        if (stepID > 2)
        {
            stepID = 0;
            ++spriteID;
            if (spriteID > 3)
            {
                spriteID = 0;
            }
        }
    }
    else if (top)
    {
        top = false;
        left = 80;
    }
    else
    {
        shouldDelete = true;
    }
}

void Coin::draw(SDL_Renderer& renderer)
{
    CCore::getMap().getBlock(50)->getSprite()->getTexture(spriteID)->draw(
        renderer, xPos + (int) CCore::getMap().getXPos(), yPos);
}

/* ******************************************** */

int Coin::getXPos()
{
    return xPos;
}

int Coin::getYPos()
{
    return yPos;
}

bool Coin::getDelete()
{
    return shouldDelete;
}