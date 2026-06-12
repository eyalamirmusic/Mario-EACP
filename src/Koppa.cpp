#include "Koppa.h"
#include "GameTime.h"
#include "Core.h"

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
        if (!CCore::getMap().checkCollisionBottom(
                (int) xPos, (int) yPos + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            if (minionState == 0)
            {
                updateYPos(2);

                jumpState = 2;

                if (yPos >= Game::getGameState().gameHeight)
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
    else if (minionState != 3 && GameTime::ticks() - 500 >= (unsigned) deadTime)
    {
        minionState = -1;
    }
}

void Koppa::draw(Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer,
                  screenX(),
                  (int) yPos + (minionState <= 1 ? -14 : 2),
                  !moveDirection);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) yPos + 2);
    }
}

void Koppa::updateXPos()
{
    // ----- moveDirection: true = LEFT, false = RIGHT
    int dir = moveDirection ? -1 : 1;

    bool hitWall =
        moveDirection
            ? CCore::getMap().checkCollisionLeftWall(
                  (int) xPos - moveSpeed, (int) yPos, hitBoxY, true)
            : CCore::getMap().checkCollisionRightWall(
                  (int) xPos + moveSpeed, (int) yPos, hitBoxX, hitBoxY, true);

    if (hitWall)
    {
        moveDirection = !moveDirection;
    }
    else
    {
        // ----- Walking Koppas turn around at ledges: probe the ground ahead
        int probeX = (int) xPos + dir * (hitBoxX / 2);
        bool LB = CCore::getMap().checkCollisionLB(
                 probeX, (int) yPos, hitBoxY + 2, false),
             RB = CCore::getMap().checkCollisionRB(
                 probeX, (int) yPos, hitBoxX, hitBoxY + 2, false);
        bool ledgeAhead = moveDirection ? (!LB && RB) : (LB && !RB);

        if (minionState == 1 && blockID != 4 && ledgeAhead)
        {
            moveDirection = !moveDirection;
            xPos -= dir * moveSpeed;
        }
        else
        {
            xPos += dir * moveSpeed;
        }
    }

    if (xPos < -hitBoxX)
    {
        minionState = -1;
    }
}

void Koppa::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void Koppa::stomped()
{
    if (minionState == 0 || minionState == 3)
    {
        minionState = 1;
        setMinion();
        rewardStomp(100, true);
    }
    else if (minionState == 1)
    {
        minionState = 2;
        setMinion();
        rewardStomp(100, true);
    }
    else
    {
        stompShell();
    }
}

void Koppa::sideHit()
{
    if (minionState == 2)
    {
        sideHitShell();
    }
    else
    {
        Minion::sideHit();
    }
}

void Koppa::collisionEffect()
{
    if (minionState != 2 && moveSpeed != 0)
    {
        moveDirection = !moveDirection;
    }
}

void Koppa::setMinionState(int minionStateToUse)
{
    minionState = minionStateToUse;

    if (minionState == 3)
    {
        deadTime = GameTime::ticks();
    }

    Minion::setMinionState(minionStateToUse);
}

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