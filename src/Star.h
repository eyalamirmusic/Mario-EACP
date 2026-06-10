#pragma once

#include "PowerUp.h"

class Star final : public PowerUp
{
public:
    Star(int xPos, int yPos, int xToUse, int yToUse);

    void update() override;
    bool updateMinion() override;

    void minionPhysics() override;

    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;
};
