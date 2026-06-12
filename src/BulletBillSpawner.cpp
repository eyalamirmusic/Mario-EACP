#include "BulletBillSpawner.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

BulletBillSpawner::BulletBillSpawner(int x, int y, int minionStateToUse)
{
    xPos = (float) x;
    yPos = (float) y;

    moveSpeed = 0;

    collisionOnlyWithPlayer = true;

    minionState = minionStateToUse;

    blockID = 0;
    minionSpawned = minionStateToUse != 0;

    srand((unsigned) time(NULL));
}

void BulletBillSpawner::update()
{
    auto& state = Game::getGameState();
    if (nextBulletBillFrameID <= 0)
    {
        if (minionState == 0)
        {
            if (xPos > -CCore::getMap().getXPos() - 64
                && xPos
                       < -CCore::getMap().getXPos() + state.gameWidth + 64 + hitBoxX)
            {
                if (!(CCore::getMap().getPlayerCenterX() > xPos - 96
                      && CCore::getMap().getPlayerCenterX() < xPos + 96))
                {
                    CCore::getMap().addBulletBill(
                        (int) xPos, (int) yPos - 14, true, minionState);
                    nextBulletBillFrameID = 145 + rand() % 145;
                }
            }
        }
        else
        {
            CCore::getMap().addBulletBill(
                (int) (-CCore::getMap().getXPos() + state.gameWidth + hitBoxX * 2),
                (int) yPos - rand() % 9 * 32 - 16,
                true,
                minionState);
            nextBulletBillFrameID = 80 + rand() % 96;
        }
    }
    else
    {
        if (!(CCore::getMap().getPlayerCenterX() > xPos - 96
              && CCore::getMap().getPlayerCenterX() < xPos + 96))
        {
            --nextBulletBillFrameID;
        }
    }
}

void BulletBillSpawner::minionPhysics() {}
