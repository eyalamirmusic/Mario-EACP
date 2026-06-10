#pragma once

#include "Minion.h"

class BulletBillSpawner : public Minion
{
public:
    BulletBillSpawner(int xPos, int yPos, int minionStateToUse);

    void Update();

    void minionPhysics();

private:
    int nextBulletBillFrameID = 12;
};
