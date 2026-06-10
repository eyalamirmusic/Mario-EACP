#pragma once

#include "Minion.h"

class CheepSpawner : public Minion
{
public:
    CheepSpawner(int iXPos, int iXEndToUse);
    ~CheepSpawner();

    void Update();
    void minionPhysics();

    void spawnCheep();
    void nextCheep();

private:
    int iXEnd;

    unsigned int iSpawnTime;
};
