#pragma once

#include "PowerUp.h"

class Flower final : public PowerUp
{
public:
    Flower(int xPos, int yPos, int xToUse, int yToUse);

    void update() override;
    bool updateMinion() override;

    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;
};
