#include "PlayerFireBall.h"
#include "Core.h"

/* ******************************************** */

PlayerFireBall::PlayerFireBall(int xPos, int yPos, bool moveDirectionToUse)
{
    xPos = (float) xPos;
    yPos = (float) yPos;

    moveDirection = moveDirectionToUse;

    killOtherUnits = true;

    minionSpawned = true;

    moveSpeed = 14;

    blockID = 62;

    jumpState = 2;

    hitBoxX = 16;
    hitBoxY = 16;
}

/* ******************************************** */

void PlayerFireBall::Update()
{
    if (destroy)
    {
        if (destroyFrameID > 10)
        {
            blockID = 63;
        }
        else if (destroyFrameID > 5)
        {
            blockID = 64;
        }
        else if (destroyFrameID > 0)
        {
            blockID = 65;
        }
        else
        {
            minionState = -1;
        }
        --destroyFrameID;
    }
    else
    {
        if (jumpState == 0)
        {
            jumpState = 1;
            currentJumpSpeed = startJumpSpeed;
            jumpDistance = 34.0f;
            currentJumpDistance = 0;
        }
        else if (jumpState == 1)
        {
            updateYPos(-1);
            currentJumpDistance += 1;

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = 2;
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
                updateYPos(1);

                jumpState = 2;

                if (yPos >= CCFG::GAME_HEIGHT)
                {
                    minionState = -1;
                }
            }
            else
            {
                jumpState = 0;
                onAnotherMinion = false;
            }
        }

        updateXPos();
    }
}

void PlayerFireBall::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (!destroy)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos,
                  !moveDirection);
    }
    else
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos()
                      - (moveDirection ? 16 : 0),
                  (int) yPos - 8,
                  !moveDirection);
    }
}

void PlayerFireBall::updateXPos()
{
    // ----- LEFT
    if (moveDirection)
    {
        if (CCore::getMap().checkCollisionLB(
                (int) xPos - moveSpeed, (int) yPos - 2, hitBoxY, true)
            || CCore::getMap().checkCollisionLT(
                (int) xPos - moveSpeed, (int) yPos + 2, true))
        {
            destroy = true;
            collisionOnlyWithPlayer = true;
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cBLOCKHIT);
        }
        else
        {
            xPos -= (jumpState == 0 ? moveSpeed : moveSpeed / 2.0f);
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
            destroy = true;
            collisionOnlyWithPlayer = true;
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cBLOCKHIT);
        }
        else
        {
            xPos += (jumpState == 0 ? moveSpeed : moveSpeed / 2.0f);
        }
    }

    if (xPos < -hitBoxX)
    {
        minionState = -1;
    }
}

void PlayerFireBall::minionPhysics()
{
    if (!destroy)
    {
        Minion::minionPhysics();
    }
}

/* ******************************************** */

void PlayerFireBall::collisionWithPlayer(bool TOP) {}

void PlayerFireBall::collisionWithAnotherUnit()
{
    destroy = true;
    collisionOnlyWithPlayer = true;
}

void PlayerFireBall::collisionEffect() {}

void PlayerFireBall::setMinionState(int minionState) {}