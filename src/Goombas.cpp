#include "Goombas.h"
#include "Core.h"

/* ******************************************** */

Goombas::Goombas(int x, int y, int blockIDToUse, bool moveDirectionToUse)
{
    xPos = (float) x;
    yPos = (float) y;
    blockID = blockIDToUse;
    moveDirection = moveDirectionToUse;
    moveSpeed = 1;
}

/* ******************************************** */

void Goombas::Update()
{
    if (minionState == 0)
    {
        updateXPos();
    }
    else if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
    else if (SDL_GetTicks() - 500 >= (unsigned) deadTime)
    {
        minionState = -1;
    }
}

void Goombas::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos + 2,
                  false);
    }
    else
    {
        img->DrawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos + 2);
    }
}

/* ******************************************** */

void Goombas::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        setMinionState(-2);
    }
    else if (TOP)
    {
        if (minionState == 0)
        {
            minionState = 1;
            blockID = CCore::getMap().getLevelType() == 0
                              || CCore::getMap().getLevelType() == 4
                          ? 1
                      : CCore::getMap().getLevelType() == 1 ? 9
                                                            : 11;
            deadTime = SDL_GetTicks();
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().startJump(1);
            points(100);
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cSTOMP);
        }
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}

/* ******************************************** */

void Goombas::setMinionState(int minionStateToUse)
{
    minionState = minionStateToUse;

    if (minionState == 1)
    {
        deadTime = SDL_GetTicks();
    }

    Minion::setMinionState(minionStateToUse);
}