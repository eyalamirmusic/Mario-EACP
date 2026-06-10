#pragma once

#include "Minion.h"

class Plant final : public Minion
{
public:
    Plant(int xPosToUse, int yPosToUse, int blockIDToUse);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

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
