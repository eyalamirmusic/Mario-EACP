#pragma once

#include "Minion.h"

class Spring final : public Minion
{
public:
    Spring(int xPos, int yPos);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;

private:
    bool inAnimation = false;
    int nextFrameID = 4;

    bool extraJump;
};
