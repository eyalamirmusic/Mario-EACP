#include "BlockDebris.h"
#include "CFG.h"
#include "Core.h"
#include "Grid.h"

BlockDebris::BlockDebris(int xPos, int yPos)
    : positionL(xPos, yPos)
    , positionR(xPos + Grid::HalfTile, yPos)
    , positionL2(xPos, yPos + Grid::HalfTile)
    , positionR2(xPos + Grid::HalfTile, yPos + Grid::HalfTile)
{
}

void BlockDebris::update()
{
    ++frameID;

    if (frameID > 4)
    {
        rotate = !rotate;
        frameID = 0;
    }

    positionL.x = (int) ((float)positionL.x - speedX);
    positionL.y = (int) ((float)positionL.y + (speedY - 3.0f)
                         + (speedY < 3      ? speedY < 2.5f ? -3 : -1.5f
                            : speedY < 3.5f ? 1.5f
                                            : 3));

    positionR.x = (int) ((float)positionR.x + speedX);
    positionR.y = (int) ((float)positionR.y + (speedY - 3.0f)
                         + (speedY < 3      ? speedY < 2.5f ? -3 : -1.5f
                            : speedY < 3.5f ? 1.5f
                                            : 3));

    positionL2.x = (int) ((float)positionL2.x - (speedX - 1.1f));
    positionL2.y = (int) ((float)positionL2.y + (speedY - 1.5f)
                          + (float)(speedY < 1.5    ? speedY < 1.3f ? -3 : -1
                             : speedY < 1.8f ? 1
                                             : 3));

    positionR2.x = (int) ((float)positionR2.x + (speedX - 1.1f));
    positionR2.y = (int) ((float)positionR2.y + (speedY - 1.5f)
                          + (float)(speedY < 1.5    ? speedY < 1.3f ? -3 : -1
                             : speedY < 1.8f ? 1
                                             : 3));

    speedY *= 1.09f;
    speedX *= 1.005f;

    if (positionL.y >= Game::getGameState().gameHeight)
    {
        debrisState = DebrisState::Delete;
    }
}

void BlockDebris::draw(Renderer& renderer)
{
    CIMG* texture = CCore::getMap()
                        .getBlock(CCore::getMap().getThemedBlockID(64, 65, 66))
                        ->getSprite()
                        ->getTexture();

    for (Vector2 position: {positionL, positionR, positionL2, positionR2})
    {
        texture->draw(renderer,
                      position.x + (int) CCore::getMap().getPos().x,
                      position.y,
                      rotate);
    }
}

BlockDebris::DebrisState BlockDebris::getDebrisState()
{
    return debrisState;
}
