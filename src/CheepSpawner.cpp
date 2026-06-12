#include "CheepSpawner.h"
#include "GameTime.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

CheepSpawner::CheepSpawner(int x, int xEndToUse)
{
    pos = {x, 0};
    xEnd = xEndToUse;

    collisionOnlyWithPlayer = true;
    hitBoxX = hitBoxY = 1;

    minionSpawned = true;

    nextCheep();

    blockID = 0;

    srand((unsigned) time(NULL));
}

void CheepSpawner::update()
{
    if (spawnTime < GameTime::ticks())
    {
        spawnCheep();
        nextCheep();
    }
}

void CheepSpawner::minionPhysics() {}

void CheepSpawner::spawnCheep()
{
    auto& state = Game::getGameState();
    if (CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x > pos.x
        && CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x
               < (float)xEnd)
    {
        CCore::getMap().addCheep({(int) (-CCore::getMap().getPos().x + 64
                                         + (float)(rand() % (state.gameWidth - 128))),
                                  state.gameHeight - 4},
                                 2,
                                 2 + rand() % Grid::TileSize,
                                 !(rand() % 4 == 0));
    }
    else
    {
        nextCheep();
    }
}

void CheepSpawner::nextCheep()
{
    spawnTime = GameTime::ticks() + 675 + rand() % 1025;
}