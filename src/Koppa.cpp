#include "Koppa.h"
#include "GameTime.h"
#include "Core.h"
#include "Grid.h"

Koppa::Koppa(PointF posToUse,
             int minionStateToUse,
             bool moveDirectionToUse,
             int blockIDToUse)
{
    pos = posToUse;
    minionState = minionStateToUse;

    moveDirection = moveDirectionToUse;
    flyDirection = moveDirectionToUse;

    moveSpeed = 1;

    blockID = blockIDToUse;

    switch (minionStateToUse)
    {
        case 0:
            hitBoxX = Grid::TileSize;
            hitBoxY = Grid::TileSize;
            break;
        case 1:
            hitBoxX = Grid::TileSize;
            hitBoxY = Grid::TileSize;
            break;
        case 2:
            hitBoxX = Grid::TileSize;
            hitBoxY = 28;
            moveSpeed = 0;
            killOtherUnits = true;
            break;
        case 3:
            hitBoxX = Grid::TileSize;
            hitBoxY = Grid::TileSize;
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
                pos.y -= 2;
                distance -= 2;
            }
            else
            {
                distance = 7 * Grid::TileSize;
                flyDirection = !flyDirection;
            }
        }
        else
        {
            if (distance > 0)
            {
                pos.y += 2;
                distance -= 2;
            }
            else
            {
                distance = 7 * Grid::TileSize;
                flyDirection = !flyDirection;
            }
        }
    }
    else if (jumpState == JumpState::Rising)
    {
        if (minionState == 0)
        {
            updateYPos(-2);
            currentJumpDistance += 2;

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = JumpState::Falling;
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
                (int) pos.x, (int) pos.y + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            if (minionState == 0)
            {
                updateYPos(2);

                jumpState = JumpState::Falling;

                if (pos.y >= (float)Game::getGameState().gameHeight)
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
            jumpState = JumpState::Grounded;
            onAnotherMinion = false;
        }
    }
}

void Koppa::update()
{
    if (minionState == 0)
    {
        updateXPos();
        if (jumpState == JumpState::Grounded)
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
                  (int) pos.y + (minionState <= 1 ? -14 : 2),
                  !moveDirection);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) pos.y + 2);
    }
}

void Koppa::updateXPos()
{
    // ----- moveDirection: true = LEFT, false = RIGHT
    int dir = moveDirection ? -1 : 1;

    bool hitWall =
        moveDirection
            ? CCore::getMap().checkCollisionLeftWall(
                  (int) pos.x - moveSpeed, (int) pos.y, hitBoxY, true)
            : CCore::getMap().checkCollisionRightWall(
                  (int) pos.x + moveSpeed, (int) pos.y, hitBoxX, hitBoxY, true);

    if (hitWall)
    {
        moveDirection = !moveDirection;
    }
    else
    {
        // ----- Walking Koppas turn around at ledges: probe the ground ahead
        int probeX = (int) pos.x + dir * (hitBoxX / 2);
        bool LB = CCore::getMap().checkCollisionLB(
                 probeX, (int) pos.y, hitBoxY + 2, false),
             RB = CCore::getMap().checkCollisionRB(
                 probeX, (int) pos.y, hitBoxX, hitBoxY + 2, false);
        bool ledgeAhead = moveDirection ? (!LB && RB) : (LB && !RB);

        if (minionState == 1 && blockID != 4 && ledgeAhead)
        {
            moveDirection = !moveDirection;
            pos.x -= (float)(dir * moveSpeed);
        }
        else
        {
            pos.x += (float)(dir * moveSpeed);
        }
    }

    if (pos.x < (float)-hitBoxX)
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
        deadTime = (int) GameTime::ticks();
    }

    Minion::setMinionState(minionStateToUse);
}

void Koppa::setMinion()
{
    switch (minionState)
    {
        case 0:
        case 3:
            hitBoxX = Grid::TileSize;
            hitBoxY = Grid::TileSize;
            break;
        case 1:
            hitBoxX = Grid::TileSize;
            hitBoxY = Grid::TileSize;
            break;
        case 2:
            hitBoxX = Grid::TileSize;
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