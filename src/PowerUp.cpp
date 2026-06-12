#include "PowerUp.h"
#include "Core.h"

void PowerUp::updateSpawnAnimation()
{
    if (inSpawnY <= 0)
    {
        inSpawnState = false;
    }
    else
    {
        if (pos.y > -5)
        {
            inSpawnY -= 2;
            pos.y -= 2;
        }
        else
        {
            inSpawnY -= 1;
            pos.y -= 1;
        }
    }
}

void PowerUp::drawSpawnBlock(Renderer& renderer, int xOffset, int yOffset)
{
    CCore::getMap()
        .getBlock(CCore::getMap().getThemedBlockID(9, 56))
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               screenX() + xOffset,
               (int) pos.y + (32 - inSpawnY)
                   - CCore::getMap().getMapBlock(x, y)->getYPos() + yOffset,
               false);
}
