#pragma once

#include "Minion.h"

class PlayerFireBall final : public Minion
{
public:
    PlayerFireBall(int X, int Y, bool moveDirectionToUse);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void updateXPos() override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void collisionWithAnotherUnit() override;

    void collisionEffect() override;

    void setMinionState(int minionState) override;

private:
    bool destroy = false;
    int destroyFrameID = 15;
};
