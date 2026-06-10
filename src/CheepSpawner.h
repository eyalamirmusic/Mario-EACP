#pragma once

#include "Minion.h"

class CheepSpawner final : public Minion
{
public:
    CheepSpawner(int xPos, int xEndToUse);

    void update() override;
    void minionPhysics() override;

    void spawnCheep();
    void nextCheep();

private:
    int xEnd;

    unsigned int spawnTime;
};
