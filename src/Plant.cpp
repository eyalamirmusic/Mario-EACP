#include "Plant.h"
#include "Core.h"

/* ******************************************** */

Plant::Plant(int xPosToUse, int yPosToUse, int blockIDToUse)
{
    xPos = (float) xPosToUse + 2;
    yPos = (float) yPosToUse + 6;

    hitBoxX = 28;
    hitBoxY = 38;

    blockID = blockIDToUse;

    time = SDL_GetTicks();

    // -- true = TOP, false = BOT
    moveDirection = true;

    X = CCore::getMap().getBlockIDX((int) xPosToUse);
    Y = CCore::getMap().getBlockIDY((int) yPosToUse);
}

/* ******************************************** */

void Plant::Update()
{
    lockPlant = CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                    >= xPos - 48
                && CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                       <= xPos + hitBoxX + 48;

    if (wait)
    {
        if ((!lockPlant || !moveDirection)
            && time + (moveDirection ? 1000 : 985) <= SDL_GetTicks())
        {
            wait = false;
        }
        else if (lockPlant && moveDirection)
        {
            time = SDL_GetTicks();
        }
    }
    else if (moveDirection)
    {
        if (length > 0)
        {
            yPos -= 1;
            length -= 1;
        }
        else
        {
            moveDirection = false;
            length = 50;
            wait = true;
            time = SDL_GetTicks();
        }
    }
    else
    {
        if (length > 0)
        {
            yPos += 1;
            length -= 1;
        }
        else if (!lockPlant)
        {
            moveDirection = true;
            length = 50;
            wait = true;
            time = SDL_GetTicks();
        }
    }
}

void Plant::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer,
              (int) (xPos + CCore::getMap().getXPos()) - 2,
              (int) yPos - 6,
              false);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getMapBlock(X + j, Y - i)->getBlockID())
                ->Draw(renderer,
                       (int) ((X + j) * 32 + CCore::getMap().getXPos()),
                       CCFG::GAME_HEIGHT - 32 * (Y - i) - 16);
        }
    }
}

void Plant::minionPhysics() {}

/* ******************************************** */

void Plant::collisionWithPlayer(bool onTOP)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        minionState = -1;
        points(200);
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}

void Plant::collisionEffect() {}

void Plant::lockMinion()
{
    if (moveDirection)
    {
        yPos += 50 - length;
    }
    else
    {
        yPos += length;
    }
    moveDirection = true;
    length = 50;
    lockPlant = true;
    wait = true;
    time = SDL_GetTicks();
}

void Plant::setMinionState(int minionStateToUse)
{
    if (minionStateToUse < 0)
    {
        minionState = -1;
        points(200);
    }
    else
    {
        minionState = minionStateToUse;
    }
}

/* ******************************************** */