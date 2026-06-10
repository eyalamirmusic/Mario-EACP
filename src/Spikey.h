#pragma once

#include "Minion.h"

class Spikey final : public Minion
{
private:
public:
    Spikey(int xPos, int yPos);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;
};
