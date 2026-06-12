#pragma once

#include "Minion.h"

class BulletBill final : public Minion
{
private:
    // ----- Right-most x the bullet may reach before it despawns (MAX X)
    int maxX = 0;

public:
    BulletBill(PointF posToUse, bool moveDirectionToUse, int minionStateToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
};
