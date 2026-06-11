#pragma once

#include "Minion.h"

class Hammer final : public Minion
{
private:
public:
    Hammer(int xPos, int yPos, bool moveDirectionToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
};
