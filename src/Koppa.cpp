#include "Koppa.h"
#include "Core.h"

/* ******************************************** */

Koppa::Koppa(
    int x, int y, int minionStateToUse, bool moveDirectionToUse, int blockIDToUse)
{
    xPos = (float) x;
    yPos = (float) y;
    minionState = minionStateToUse;

    moveDirection = moveDirectionToUse;
    flyDirection = moveDirectionToUse;

    moveSpeed = 1;

    blockID = blockIDToUse;

    switch (minionStateToUse)
    {
        case 0:
            hitBoxX = 32;
            hitBoxY = 32;
            break;
        case 1:
            hitBoxX = 32;
            hitBoxY = 32;
            break;
        case 2:
            hitBoxX = 32;
            hitBoxY = 28;
            moveSpeed = 0;
            killOtherUnits = true;
            break;
        case 3:
            hitBoxX = 32;
            hitBoxY = 32;
            moveDirection = true;
            break;
    }
}

/* ******************************************** */

void Koppa::minionPhysics()
{
    if (minionState == 3)
    {
        if (flyDirection)
        {
            if (distance > 0)
            {
                yPos -= 2;
                distance -= 2;
            }
            else
            {
                distance = 7 * 32;
                flyDirection = !flyDirection;
            }
        }
        else
        {
            if (distance > 0)
            {
                yPos += 2;
                distance -= 2;
            }
            else
            {
                distance = 7 * 32;
                flyDirection = !flyDirection;
            }
        }
    }
    else if (jumpState == 1)
    {
        if (minionState == 0)
        {
            updateYPos(-2);
            currentJumpDistance += 2;

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = 2;
            }
        }
        else
        {
            Minion::physicsState1();
        }
    }
    else
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + 2, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            if (minionState == 0)
            {
                updateYPos(2);

                jumpState = 2;

                if (yPos >= CCFG::GAME_HEIGHT)
                {
                    minionState = -1;
                }
            }
            else
            {
                Minion::physicsState2();
            }
        }
        else
        {
            jumpState = 0;
            onAnotherMinion = false;
        }
    }
}

void Koppa::update()
{
    if (minionState == 0)
    {
        updateXPos();
        if (jumpState == 0)
        {
            startJump(1);
        }
    }
    else if (minionState == 1)
    {
        updateXPos();
    }
    else if (minionState == 2)
    {
        updateXPos();
    }
    else if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
    else if (minionState != 3 && SDL_GetTicks() - 500 >= (unsigned) deadTime)
    {
        minionState = -1;
    }
}

void Koppa::draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos + (minionState <= 1 ? -14 : 2),
                  !moveDirection);
    }
    else
    {
        img->drawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos + 2);
    }
}

void Koppa::updateXPos()
{
    // ----- LEFT
    if (moveDirection)
    {
        if (CCore::getMap().checkCollisionLB(
                (int) xPos - moveSpeed, (int) yPos - 2, hitBoxY, true)
            || CCore::getMap().checkCollisionLT(
                (int) xPos - moveSpeed, (int) yPos + 2, true))
        {
            moveDirection = !moveDirection;
        }
        else
        {
            bool LB = CCore::getMap().checkCollisionLB(
                     (int) xPos + hitBoxX / 2, (int) yPos, hitBoxY + 2, false),
                 RB = CCore::getMap().checkCollisionRB((int) xPos + hitBoxX / 2,
                                                       (int) yPos,
                                                       hitBoxX,
                                                       hitBoxY + 2,
                                                       false);
            if ((minionState == 1 && blockID != 4) && ((!LB && RB)))
            {
                moveDirection = !moveDirection;
                xPos += moveSpeed;
            }
            else
            {
                xPos -= moveSpeed;
            }
        }
    }
    // ----- RIGHT
    else
    {
        if (CCore::getMap().checkCollisionRB(
                (int) xPos + moveSpeed, (int) yPos - 2, hitBoxX, hitBoxY, true)
            || CCore::getMap().checkCollisionRT(
                (int) xPos + moveSpeed, (int) yPos + 2, hitBoxX, true))
        {
            moveDirection = !moveDirection;
        }
        else
        {
            bool LB = CCore::getMap().checkCollisionLB(
                     (int) xPos - hitBoxX / 2, (int) yPos, hitBoxY + 2, false),
                 RB = CCore::getMap().checkCollisionRB((int) xPos - hitBoxX / 2,
                                                       (int) yPos,
                                                       hitBoxX,
                                                       hitBoxY + 2,
                                                       false);
            if ((minionState == 1 && blockID != 4) && ((LB && !RB)))
            {
                moveDirection = !moveDirection;
                xPos -= moveSpeed;
            }
            else
            {
                xPos += moveSpeed;
            }
        }
    }

    if (xPos < -hitBoxX)
    {
        minionState = -1;
    }
}

/* ******************************************** */

void Koppa::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        setMinionState(-2);
    }
    else if (TOP)
    {
        if (minionState == 0 || minionState == 3)
        {
            minionState = 1;
            setMinion();
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().startJump(1);
            CCore::getMap().getPlayer().setYPos(
                (float) CCore::getMap().getPlayer().getYPos() - 4);
            points(100);
            CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
        }
        else if (minionState == 1)
        {
            minionState = 2;
            setMinion();
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().startJump(1);
            CCore::getMap().getPlayer().setYPos(
                (float) CCore::getMap().getPlayer().getYPos() - 4);
            points(100);
            CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
        }
        else
        {
            if (moveSpeed > 0)
            {
                moveSpeed = 0;
            }
            else
            {
                if ((xPos + hitBoxX) / 2
                    < (CCore::getMap().getPlayer().getXPos()
                       - CCore::getMap().getXPos()
                       + CCore::getMap().getPlayer().getHitBoxX())
                          / 2)
                {
                    moveDirection = true;
                }
                else
                {
                    moveDirection = false;
                }

                moveSpeed = 6;
            }

            CCore::getMap().getPlayer().setYPos(
                (float) CCore::getMap().getPlayer().getYPos() - 4);
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().startJump(1);
            points(100);
            CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
        }
    }
    else
    {
        if (minionState == 2)
        {
            if (moveSpeed == 0)
            {
                //moveDirection = !CCore::getMap().getPlayer().getMoveDirection();
                moveDirection =
                    (xPos + hitBoxX / 2
                     < CCore::getMap().getPlayer().getXPos()
                           - CCore::getMap().getXPos()
                           + CCore::getMap().getPlayer().getHitBoxX() / 2);
                if (moveDirection)
                    xPos -= CCore::getMap().getPlayer().getMoveSpeed() + 1;
                else
                    xPos += CCore::getMap().getPlayer().getMoveSpeed() + 1;
                moveSpeed = 6;
                CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
            }
            else
            {
                CCore::getMap().playerDeath(true, false);
            }
        }
        else
        {
            CCore::getMap().playerDeath(true, false);
        }
    }
}

void Koppa::collisionEffect()
{
    if (minionState != 2 && moveSpeed != 0)
    {
        moveDirection = !moveDirection;
    }
}

/* ******************************************** */

void Koppa::setMinionState(int minionStateToUse)
{
    minionState = minionStateToUse;

    if (minionState == 3)
    {
        deadTime = SDL_GetTicks();
    }

    Minion::setMinionState(minionStateToUse);
}

/* ******************************************** */

void Koppa::setMinion()
{
    switch (minionState)
    {
        case 0:
        case 3:
            hitBoxX = 32;
            hitBoxY = 32;
            break;
        case 1:
            hitBoxX = 32;
            hitBoxY = 32;
            break;
        case 2:
            hitBoxX = 32;
            hitBoxY = 28;
            moveSpeed = 0;
            killOtherUnits = true;
            break;
    }

    switch (blockID)
    {
        case 7:
            blockID = 4;
            break;
        case 14:
            blockID = 12;
            break;
        case 17:
            blockID = 15;
            break;
        case 4:
            blockID = 5;
            break;
        case 12:
            blockID = 13;
            break;
        case 15:
            blockID = 16;
            break;
    }
}