#pragma once

#include "Minion.h"

class Toad final : public Minion
{
private:
public:
    Toad(int xPos, int yPos, bool peach);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;
    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;
};
