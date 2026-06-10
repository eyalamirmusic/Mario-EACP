#pragma once

#include "Minion.h"

class CheepSpawner : public Minion
{
public:
    CheepSpawner(int xPos, int xEndToUse);

    void Update();
    void minionPhysics();

    void spawnCheep();
    void nextCheep();

private:
    int xEnd;

    unsigned int spawnTime;
};
