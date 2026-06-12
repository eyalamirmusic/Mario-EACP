#pragma once

#include "Minion.h"

class BulletBillSpawner final : public Minion
{
public:
    BulletBillSpawner(PointF posToUse, int minionStateToUse);

    void update() override;

    void minionPhysics() override;

private:
    int nextBulletBillFrameID = 12;
};
