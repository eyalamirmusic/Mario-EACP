#include "HammerBro.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

HammerBro::HammerBro(int iXPos, int iYPos)
{
    fXPos = (float) iXPos;
    fYPos = (float) iYPos + 18;

    moveDIR = true;
    moveDirection = true;
    moveSpeed = 1;
    minionState = 0;

    iHitBoxX = 32;
    iHitBoxY = 48;

    iBlockID =
        CCore::getMap()->getLevelType() == 0 || CCore::getMap()->getLevelType() == 4
            ? 43
            : 45;

    moveDistance = 16.0f;

    newY = true;

    srand((unsigned) time(NULL));

    nextJumpFrameID = rand() % 175 + 125;
    currentJumpDistance = 0;
    jumpDistance = 0;

    hammerID = 0;
    nextHammerFrameID = 65;
}

HammerBro::~HammerBro() {}

/* ******************************************** */

void HammerBro::Update()
{
    if (minionState != -2)
    {
        moveDirection =
            !(CCore::getMap()->getPlayer()->getXPos() - CCore::getMap()->getXPos()
                  + CCore::getMap()->getPlayer()->getHitBoxX() / 2
              > fXPos + iHitBoxX / 2);

        if (moveDistance > 0)
        {
            moveDistance -= 0.5f;

            if (jumpState == 1)
            {
                fXPos += moveDIR ? -0.5f : 0.5f;
            }
            if (moveDIR)
            {
                if (!CCore::getMap()->checkCollisionLB(
                        (int) fXPos - moveSpeed, (int) fYPos - 2, iHitBoxY, true)
                    && !CCore::getMap()->checkCollisionLT(
                        (int) fXPos - moveSpeed, (int) fYPos + 2, true))
                {
                    fXPos += -0.5f;
                }
            }
            else
            {
                if (!CCore::getMap()->checkCollisionRB((int) fXPos + moveSpeed,
                                                       (int) fYPos - 2,
                                                       iHitBoxX,
                                                       iHitBoxY,
                                                       true)
                    && !CCore::getMap()->checkCollisionRT(
                        (int) fXPos + moveSpeed, (int) fYPos + 2, iHitBoxX, true))
                {
                    fXPos += 0.5f;
                }
            }
        }
        else
        {
            moveDistance = 1 * 32 + 16;
            moveDIR = !moveDIR;
        }

        if (currentJumpDistance > 0)
        {
            if (newY)
            {
                fYPos -= 4;
                currentJumpDistance -= 4;
            }
            else
            {
                if (jumpDistance > 0)
                {
                    fYPos -= 4;
                    jumpDistance -= 4;
                }
                else
                {
                    fYPos += 4;
                    currentJumpDistance -= 4;
                }
            }
        }
        else if (nextJumpFrameID < 0)
        {
            currentJumpDistance = 4 * 32 + 16;
            jumpDistance = 16;
            nextJumpFrameID = rand() % 295 + 215;
            jumpState = 1;
            if (fYPos + iHitBoxY < CCFG::GAME_HEIGHT - 16 - 4 * 32)
            {
                newY = rand() % 3 == 0;
            }
            else
            {
                newY = true;
            }
        }
        else
        {
            --nextJumpFrameID;
            jumpState = 2;
        }

        if (nextHammerFrameID < 15)
        {
            iBlockID = CCore::getMap()->getLevelType() == 0
                               || CCore::getMap()->getLevelType() == 4
                           ? 44
                           : 46;
        }
        else
        {
            iBlockID = CCore::getMap()->getLevelType() == 0
                               || CCore::getMap()->getLevelType() == 4
                           ? 43
                           : 45;
        }

        if (nextHammerFrameID < 0)
        {
            nextHammerFrameID = rand() % 95 + 95;
            CCore::getMap()->addHammer(
                (int) (fXPos + iHitBoxX / 2), (int) (fYPos - 18), !moveDirection);
            if (hammerID < 2 - rand() % 2)
            {
                ++hammerID;
                nextHammerFrameID /= 4;
            }
            else
            {
                hammerID = 0;
            }
        }
        else
        {
            --nextHammerFrameID;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void HammerBro::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    if (minionState != -2)
    {
        iIMG->Draw(rR,
                   (int) fXPos + (int) CCore::getMap()->getXPos(),
                   (int) fYPos - 18,
                   moveDirection);
    }
    else
    {
        iIMG->DrawVert(
            rR, (int) fXPos + (int) CCore::getMap()->getXPos(), (int) fYPos - 18);
    }
}

void HammerBro::minionPhysics()
{
    if (jumpState == 1)
    {
    }
    else
    {
        if (!CCore::getMap()->checkCollisionLB(
                (int) fXPos + 2, (int) fYPos + 2, iHitBoxY, true)
            && !CCore::getMap()->checkCollisionRB(
                (int) fXPos - 2, (int) fYPos + 2, iHitBoxX, iHitBoxY, true))
        {
            Minion::physicsState2();
        }
        else
        {
            jumpState = 0;
        }
    }
}

/* ******************************************** */

void HammerBro::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap()->getPlayer()->getStarEffect() || TOP)
    {
        setMinionState(-2);
    }
    else
    {
        CCore::getMap()->playerDeath(true, false);
    }
}

void HammerBro::collisionEffect() {}