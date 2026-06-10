#include "BulletBillSpawner.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

BulletBillSpawner::BulletBillSpawner(int xPos, int yPos, int minionStateToUse)
{
    xPos = (float) xPos;
    yPos = (float) yPos;

    moveSpeed = 0;

    collisionOnlyWithPlayer = true;

    minionState = minionStateToUse;

    blockID = 0;
    minionSpawned = minionStateToUse != 0;

    srand((unsigned) time(NULL));
}

/* ******************************************** */

void BulletBillSpawner::Update()
{
    if (nextBulletBillFrameID <= 0)
    {
        if (minionState == 0)
        {
            if (xPos > -CCore::getMap().getXPos() - 64
                && xPos < -CCore::getMap().getXPos() + CCFG::GAME_WIDTH + 64
                              + hitBoxX)
            {
                if (!(CCore::getMap().getPlayer().getXPos()
                              - CCore::getMap().getXPos()
                              + CCore::getMap().getPlayer().getHitBoxX() / 2
                          > xPos - 96
                      && CCore::getMap().getPlayer().getXPos()
                                 - CCore::getMap().getXPos()
                                 + CCore::getMap().getPlayer().getHitBoxX() / 2
                             < xPos + 96))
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
                (int) (-CCore::getMap().getXPos() + CCFG::GAME_WIDTH + hitBoxX * 2),
                (int) yPos - rand() % 9 * 32 - 16,
                true,
                minionState);
            nextBulletBillFrameID = 80 + rand() % 96;
        }
    }
    else
    {
        if (!(CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                      + CCore::getMap().getPlayer().getHitBoxX() / 2
                  > xPos - 96
              && CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                         + CCore::getMap().getPlayer().getHitBoxX() / 2
                     < xPos + 96))
        {
            --nextBulletBillFrameID;
        }
    }
}

void BulletBillSpawner::minionPhysics() {}

/* ******************************************** */