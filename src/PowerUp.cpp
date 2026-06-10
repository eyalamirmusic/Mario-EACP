#include "PowerUp.h"
#include "Core.h"

/* ******************************************** */

void PowerUp::updateSpawnAnimation()
{
    if (inSpawnY <= 0)
    {
        inSpawnState = false;
    }
    else
    {
        if (yPos > -5)
        {
            inSpawnY -= 2;
            yPos -= 2;
        }
        else
        {
            inSpawnY -= 1;
            yPos -= 1;
        }
    }
}

void PowerUp::drawSpawnBlock(SDL_Renderer& renderer, int xOffset, int yOffset)
{
    CCore::getMap()
        .getBlock(CCore::getMap().getThemedBlockID(9, 56))
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               (int) xPos + (int) CCore::getMap().getXPos() + xOffset,
               (int) yPos + (32 - inSpawnY)
                   - CCore::getMap().getMapBlock(x, y)->getYPos() + yOffset,
               false);
}
