#include "HammerBro.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

HammerBro::HammerBro(PointF posToUse)
{
    pos = posToUse.translated(0, 18);

    moveDirection = true;
    moveSpeed = 1;
    minionState = 0;

    hitBoxX = Grid::TileSize;
    hitBoxY = 48;

    blockID = CCore::getMap().getThemedBlockID(43, 45);

    srand((unsigned) time(NULL));

    nextJumpFrameID = rand() % 175 + 125;
    currentJumpDistance = 0;
    jumpDistance = 0;
}

void HammerBro::update()
{
    if (minionState != -2)
    {
        moveDirection = !(CCore::getMap().getPlayerCenterX() > pos.x + (float)(hitBoxX / 2));

        if (moveDistance > 0)
        {
            moveDistance -= 0.5f;

            if (jumpState == JumpState::Rising)
            {
                pos.x += moveDIR ? -0.5f : 0.5f;
            }
            if (moveDIR)
            {
                if (!CCore::getMap().checkCollisionLeftWall(
                        (int) pos.x - moveSpeed, (int) pos.y, hitBoxY, true))
                {
                    pos.x += -0.5f;
                }
            }
            else
            {
                if (!CCore::getMap().checkCollisionRightWall((int) pos.x + moveSpeed,
                                                             (int) pos.y,
                                                             hitBoxX,
                                                             hitBoxY,
                                                             true))
                {
                    pos.x += 0.5f;
                }
            }
        }
        else
        {
            moveDistance = 1 * Grid::TileSize + Grid::HalfTile;
            moveDIR = !moveDIR;
        }

        if (currentJumpDistance > 0)
        {
            if (newY)
            {
                pos.y -= 4;
                currentJumpDistance -= 4;
            }
            else
            {
                if (jumpDistance > 0)
                {
                    pos.y -= 4;
                    jumpDistance -= 4;
                }
                else
                {
                    pos.y += 4;
                    currentJumpDistance -= 4;
                }
            }
        }
        else if (nextJumpFrameID < 0)
        {
            currentJumpDistance = 4 * Grid::TileSize + Grid::HalfTile;
            jumpDistance = 16;
            nextJumpFrameID = rand() % 295 + 215;
            jumpState = JumpState::Rising;
            if (pos.y + (float)hitBoxY < (float)Game::getGameState().gameHeight - Grid::HalfTile - 4 * Grid::TileSize)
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
            jumpState = JumpState::Falling;
        }

        if (nextHammerFrameID < 15)
        {
            blockID = CCore::getMap().getThemedBlockID(44, 46);
        }
        else
        {
            blockID = CCore::getMap().getThemedBlockID(43, 45);
        }

        if (nextHammerFrameID < 0)
        {
            nextHammerFrameID = rand() % 95 + 95;
            CCore::getMap().addHammer(
                {(int) (pos.x + (float)(hitBoxX / 2)), (int) (pos.y - 18)}, !moveDirection);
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

void HammerBro::draw(Renderer& renderer, CIMG* img)
{
    drawAliveOrDead(renderer, img, 0, -18, moveDirection);
}

void HammerBro::minionPhysics()
{
    if (jumpState == JumpState::Rising)
    {
    }
    else
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) pos.x, (int) pos.y + 2, hitBoxX, hitBoxY, true))
        {
            Minion::physicsState2();
        }
        else
        {
            jumpState = JumpState::Grounded;
        }
    }
}

void HammerBro::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void HammerBro::stomped()
{
    setMinionState(-2);
}

void HammerBro::collisionEffect() {}