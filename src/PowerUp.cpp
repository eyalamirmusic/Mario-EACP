#include "PowerUp.h"
#include "Core.h"
#include "Grid.h"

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
               (int) pos.y + (Grid::TileSize - inSpawnY)
                   - CCore::getMap().getMapBlock(x, y)->getYPos() + yOffset,
               false);
}
