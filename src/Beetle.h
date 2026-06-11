#pragma once

#include "Minion.h"

class Beetle final : public Minion
{
private:
public:
    Beetle(int xPos, int yPos, bool moveDirectionToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
    void sideHit() override;

    void collisionEffect() override;

    void setMinionState(int minionState) override;
};
