#pragma once

#include "Minion.h"

class Plant final : public Minion
{
public:
    Plant(PointF posToUse, int blockIDToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void collisionEffect() override;

    void lockMinion() override;

    void setMinionState(int minionStateToUse) override;

private:
    bool wait = true;
    unsigned int time;

    bool lockPlant = false;

    int length = 50;

    int X, Y;
};
