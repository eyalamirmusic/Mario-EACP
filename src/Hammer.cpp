#include "Hammer.h"
#include "Core.h"

/* ******************************************** */

Hammer::Hammer(int iXPos, int iYPos, bool moveDirectionToUse)
{
    fXPos = (float) iXPos + 4;
    fYPos = (float) iYPos + 4;

    iBlockID =
        CCore::getMap()->getLevelType() == 0 || CCore::getMap()->getLevelType() == 4
            ? 47
            : 48;

    iHitBoxX = 24;
    iHitBoxY = 24;

    moveDirection = moveDirectionToUse;
    jumpState = 1;
    jumpDistance = 48;
    currentJumpDistance = 0;
    moveSpeed = 0;
    minionState = 0;

    collisionOnlyWithPlayer = true;

    minionSpawned = true;
}

Hammer::~Hammer() {}

/* ******************************************** */

void Hammer::Update()
{
    if (minionState != -2)
    {
        ++moveSpeed;
        if (moveSpeed > 35)
        {
            fXPos += moveDirection ? 3 : -3;
        }
        else if (moveSpeed > 15)
        {
            fXPos += moveDirection ? 2.5f : -2.5f;
        }
        else
        {
            fXPos += moveDirection ? 2 : -2;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void Hammer::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    if (minionState != -2)
    {
        iIMG->Draw(rR,
                   (int) fXPos + (int) CCore::getMap()->getXPos() - 4,
                   (int) fYPos - 4,
                   false);
    }
    else
    {
        iIMG->DrawVert(
            rR, (int) fXPos + (int) CCore::getMap()->getXPos() - 4, (int) fYPos - 4);
    }
}

void Hammer::minionPhysics()
{
    if (jumpState == 1)
    {
        Minion::physicsState1();
    }
    else
    {
        currentFallingSpeed *= 1.06f;

        if (currentFallingSpeed > startJumpSpeed)
        {
            currentFallingSpeed = startJumpSpeed;
        }

        fYPos += currentFallingSpeed;

        if (fYPos >= CCFG::GAME_HEIGHT)
        {
            minionState = -1;
        }
    }
}

/* ******************************************** */

void Hammer::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap()->getPlayer()->getStarEffect())
    {
        setMinionState(-2);
    }
    else
    {
        CCore::getMap()->playerDeath(true, false);
    }
}