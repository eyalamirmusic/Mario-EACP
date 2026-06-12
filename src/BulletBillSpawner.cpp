#include "BulletBillSpawner.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

BulletBillSpawner::BulletBillSpawner(PointF posToUse, int minionStateToUse)
{
    pos = posToUse;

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
            if (pos.x > -CCore::getMap().getPos().x - 64
                && pos.x < -CCore::getMap().getPos().x + (float)state.gameWidth + 64
                               + (float)hitBoxX)
            {
                if (!(CCore::getMap().getPlayerCenterX() > pos.x - 96
                      && CCore::getMap().getPlayerCenterX() < pos.x + 96))
                {
                    CCore::getMap().addBulletBill(
                        {(int) pos.x, (int) pos.y - 14}, true, minionState);
                    nextBulletBillFrameID = 145 + rand() % 145;
                }
            }
        }
        else
        {
            CCore::getMap().addBulletBill(
                {(int) (-CCore::getMap().getPos().x + (float)state.gameWidth + (float)hitBoxX * 2),
                 (int) pos.y - rand() % 9 * Grid::TileSize - Grid::HalfTile},
                true,
                minionState);
            nextBulletBillFrameID = 80 + rand() % 96;
        }
    }
    else
    {
        if (!(CCore::getMap().getPlayerCenterX() > pos.x - 96
              && CCore::getMap().getPlayerCenterX() < pos.x + 96))
        {
            --nextBulletBillFrameID;
        }
    }
}

void BulletBillSpawner::minionPhysics() {}
