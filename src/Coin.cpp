/************************
 * @author �ukasz Jakowski
 * @since  20.04.2014 14:32
 * 
 ************************/

#include "Coin.h"
#include "Core.h"

Coin::Coin(int xPosToUse, int yPosToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
}

void Coin::update()
{
    if (left > 0)
    {
        left -= 5;
        pos.y = pos.y + (top ? -5 : 5);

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

void Coin::draw(Renderer& renderer)
{
    CCore::getMap().getBlock(50)->getSprite()->getTexture(spriteID)->draw(
        renderer, pos.x + (int) CCore::getMap().getXPos(), pos.y);
}

int Coin::getXPos()
{
    return pos.x;
}

int Coin::getYPos()
{
    return pos.y;
}

bool Coin::getDelete()
{
    return shouldDelete;
}