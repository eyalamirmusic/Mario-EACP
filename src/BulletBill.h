#pragma once

#include "Minion.h"

class BulletBill final : public Minion
{
private:
public:
    BulletBill(int xPos, int yPos, bool moveDirectionToUse, int minionStateToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
};
