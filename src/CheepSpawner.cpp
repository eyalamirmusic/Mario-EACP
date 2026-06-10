#include "CheepSpawner.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

CheepSpawner::CheepSpawner(int xPos, int xEndToUse)
{
    xPos = (float) xPos;
    yPos = 0;
    xEnd = xEndToUse;

    collisionOnlyWithPlayer = true;
    hitBoxX = hitBoxY = 1;

    minionSpawned = true;

    nextCheep();

    blockID = 0;

    srand((unsigned) time(NULL));
}

/* ******************************************** */

void CheepSpawner::Update()
{
    if (spawnTime < SDL_GetTicks())
    {
        spawnCheep();
        nextCheep();
    }
}

void CheepSpawner::minionPhysics() {}

/* ******************************************** */

void CheepSpawner::spawnCheep()
{
    if (CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos() > xPos
        && CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos() < xEnd)
    {
        CCore::getMap().addCheep((int) (-CCore::getMap().getXPos() + 64
                                        + rand() % (CCFG::GAME_WIDTH - 128)),
                                 CCFG::GAME_HEIGHT - 4,
                                 2,
                                 2 + rand() % 32,
                                 !(rand() % 4 == 0));
    }
    else
    {
        nextCheep();
    }
}

void CheepSpawner::nextCheep()
{
    spawnTime = SDL_GetTicks() + 675 + rand() % 1025;
}