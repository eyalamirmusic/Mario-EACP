#include "BlockDebris.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

BlockDebris::BlockDebris(int xPos, int yPos)
{
    positionL = new Vector2(xPos, yPos);
    positionR = new Vector2(xPos + 16, yPos);
    positionL2 = new Vector2(xPos, yPos + 16);
    positionR2 = new Vector2(xPos + 16, yPos + 16);
}

/* ******************************************** */

void BlockDebris::update()
{
    ++frameID;

    if (frameID > 4)
    {
        rotate = !rotate;
        frameID = 0;
    }

    positionL->setX((int) (positionL->getX() - speedX));
    positionL->setY((int) (positionL->getY() + (speedY - 3.0f)
                           + (speedY < 3      ? speedY < 2.5f ? -3 : -1.5f
                              : speedY < 3.5f ? 1.5f
                                              : 3)));

    positionR->setX((int) (positionR->getX() + speedX));
    positionR->setY((int) (positionR->getY() + (speedY - 3.0f)
                           + (speedY < 3      ? speedY < 2.5f ? -3 : -1.5f
                              : speedY < 3.5f ? 1.5f
                                              : 3)));

    positionL2->setX((int) (positionL2->getX() - (speedX - 1.1f)));
    positionL2->setY((int) (positionL2->getY() + (speedY - 1.5f)
                            + (speedY < 1.5    ? speedY < 1.3f ? -3 : -1
                               : speedY < 1.8f ? 1
                                               : 3)));

    positionR2->setX((int) (positionR2->getX() + (speedX - 1.1f)));
    positionR2->setY((int) (positionR2->getY() + (speedY - 1.5f)
                            + (speedY < 1.5    ? speedY < 1.3f ? -3 : -1
                               : speedY < 1.8f ? 1
                                               : 3)));

    speedY *= 1.09f;
    speedX *= 1.005f;

    if (positionL->getY() >= CCFG::GAME_HEIGHT)
    {
        debrisState = -1;
    }
}

void BlockDebris::draw(SDL_Renderer& renderer)
{
    CCore::getMap()
        .getBlock(CCore::getMap().getLevelType() == 0
                          || CCore::getMap().getLevelType() == 4
                      ? 64
                  : CCore::getMap().getLevelType() == 1 ? 65
                                                        : 66)
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               positionL->getX() + (int) CCore::getMap().getXPos(),
               positionL->getY(),
               rotate);
    CCore::getMap()
        .getBlock(CCore::getMap().getLevelType() == 0
                          || CCore::getMap().getLevelType() == 4
                      ? 64
                  : CCore::getMap().getLevelType() == 1 ? 65
                                                        : 66)
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               positionR->getX() + (int) CCore::getMap().getXPos(),
               positionR->getY(),
               rotate);
    CCore::getMap()
        .getBlock(CCore::getMap().getLevelType() == 0
                          || CCore::getMap().getLevelType() == 4
                      ? 64
                  : CCore::getMap().getLevelType() == 1 ? 65
                                                        : 66)
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               positionL2->getX() + (int) CCore::getMap().getXPos(),
               positionL2->getY(),
               rotate);
    CCore::getMap()
        .getBlock(CCore::getMap().getLevelType() == 0
                          || CCore::getMap().getLevelType() == 4
                      ? 64
                  : CCore::getMap().getLevelType() == 1 ? 65
                                                        : 66)
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               positionR2->getX() + (int) CCore::getMap().getXPos(),
               positionR2->getY(),
               rotate);
}

/* ******************************************** */

int BlockDebris::getDebrisState()
{
    return debrisState;
}