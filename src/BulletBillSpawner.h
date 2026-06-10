#pragma once

#include "Minion.h"

class BulletBillSpawner : public Minion
{
public:
    BulletBillSpawner(int iXPos, int iYPos, int minionStateToUse);
    ~BulletBillSpawner();

    void Update();

    void minionPhysics();

private:
    int nextBulletBillFrameID;
};
