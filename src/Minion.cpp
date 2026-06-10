#include "Minion.h"
#include "Core.h"

/* ******************************************** */

void Minion::update() {}
void Minion::draw(SDL_Renderer&, CIMG*) {}

void Minion::drawAliveOrDead(
    SDL_Renderer& renderer, CIMG* img, int xOffset, int yOffset, bool flip)
{
    if (minionState != -2)
    {
        img->draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos() + xOffset,
                  (int) yPos + yOffset,
                  flip);
    }
    else
    {
        img->drawVert(renderer,
                      (int) xPos + (int) CCore::getMap().getXPos() + xOffset,
                      (int) yPos + yOffset);
    }
}

bool Minion::updateMinion()
{
    if (!minionSpawned)
    {
        spawn();
    }
    else
    {
        minionPhysics();
    }

    return minionSpawned;
}

void Minion::minionPhysics()
{
    if (jumpState == 1)
    {
        physicsState1();
    }
    else
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + 2, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            physicsState2();
        }
        else
        {
            jumpState = 0;
            onAnotherMinion = false;
        }
    }
}

void Minion::physicsState1()
{
    updateYPos(-(int) currentJumpSpeed);
    currentJumpDistance += (int) currentJumpSpeed;

    currentJumpSpeed *=
        (currentJumpDistance / jumpDistance > 0.75f ? 0.972f : 0.986f);

    if (currentJumpSpeed < 2.5f)
    {
        currentJumpSpeed = 2.5f;
    }

    if (jumpDistance <= currentJumpDistance)
    {
        jumpState = 2;
    }
}

void Minion::physicsState2()
{
    currentFallingSpeed *= 1.06f;

    if (currentFallingSpeed > startJumpSpeed)
    {
        currentFallingSpeed = startJumpSpeed;
    }

    updateYPos((int) currentFallingSpeed);

    jumpState = 2;

    if (yPos >= CCFG::GAME_HEIGHT)
    {
        minionState = -1;
    }
}

void Minion::updateXPos()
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
            if (killOtherUnits && xPos > -CCore::getMap().getXPos() - 64
                && xPos < -CCore::getMap().getXPos() + CCFG::GAME_WIDTH + 64
                              + hitBoxX)
                CCFG::getMusic().playChunk(CCFG::getMusic().cBLOCKHIT);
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
            moveDirection = !moveDirection;
            if (killOtherUnits && xPos > -CCore::getMap().getXPos() - 64
                && xPos < -CCore::getMap().getXPos() + CCFG::GAME_WIDTH + 64
                              + hitBoxX)
                CCFG::getMusic().playChunk(CCFG::getMusic().cBLOCKHIT);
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

void Minion::updateYPos(int n)
{
    if (n > 0)
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + n, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + n, hitBoxX, hitBoxY, true))
        {
            yPos += n;
        }
        else
        {
            if (jumpState == 1)
            {
                jumpState = 2;
            }
            updateYPos(n - 1);
        }
    }
    else if (n < 0)
    {
        if (!CCore::getMap().checkCollisionLT((int) xPos + 2, (int) yPos + n, true)
            && !CCore::getMap().checkCollisionRT(
                (int) xPos - 2, (int) yPos + n, hitBoxX, true))
        {
            yPos += n;
        }
        else
        {
            if (jumpState == 1)
            {
                jumpState = 2;
            }
            updateYPos(n + 1);
        }
    }

    if ((int) yPos % 2 == 1)
    {
        yPos += 1;
    }
}

void Minion::collisionEffect()
{
    if (minionSpawned)
        moveDirection = !moveDirection;
}

void Minion::collisionWithPlayer(bool) {}

void Minion::collisionWithAnotherUnit() {};

void Minion::lockMinion() {}

/* ******************************************** */

void Minion::spawn()
{
    if ((xPos >= -CCore::getMap().getXPos()
         && xPos <= -CCore::getMap().getXPos() + CCFG::GAME_WIDTH)
        || (xPos + hitBoxX >= -CCore::getMap().getXPos()
            && xPos + hitBoxX <= -CCore::getMap().getXPos() + CCFG::GAME_WIDTH))
    {
        minionSpawned = true;
    }
}

void Minion::startJump(int h)
{
    jumpState = 1;
    currentJumpSpeed = startJumpSpeed;
    jumpDistance = 32 * h + 16.0f;
    currentJumpDistance = 0;
}

void Minion::resetJump()
{
    jumpState = 0;
    currentFallingSpeed = 2.7f;
}

void Minion::points(int points)
{
    CCore::getMap().addPoints(
        (int) xPos + 7,
        (int) yPos,
        std::to_string(points * CCore::getMap().getPlayer().getComboPoints()),
        8,
        16);
    CCore::getMap().getPlayer().setScore(
        CCore::getMap().getPlayer().getScore()
        + points * CCore::getMap().getPlayer().getComboPoints());
    CCore::getMap().getPlayer().addComboPoints();
}

void Minion::minionDeathAnimation()
{
    xPos += (moveDirection ? -1.5f : 1.5f);
    yPos += 2 * (deadTime > 8 ? -1 : deadTime > 2 ? 1 : 4.25f);

    if (deadTime > 0)
    {
        --deadTime;
    }

    if (yPos > CCFG::GAME_HEIGHT)
    {
        minionState = -1;
    }
}

/* ******************************************** */

int Minion::getBloockID()
{
    return blockID;
}

void Minion::setBlockID(int blockIDToUse)
{
    blockID = blockIDToUse;
}

int Minion::getXPos()
{
    return (int) xPos;
}

int Minion::getYPos()
{
    return (int) yPos;
}

void Minion::setYPos(int yPosToUse)
{
    yPos = (float) yPosToUse;
}

int Minion::getMinionState()
{
    return minionState;
}

void Minion::setMinionState(int minionStateToUse)
{
    minionState = minionStateToUse;
    if (minionStateToUse == -2)
    {
        deadTime = 16;
        yPos -= hitBoxY / 4;
        points(200);
        collisionOnlyWithPlayer = true;
        CCFG::getMusic().playChunk(CCFG::getMusic().cSHOT);
    }
}

bool Minion::getPowerUP()
{
    return true;
}