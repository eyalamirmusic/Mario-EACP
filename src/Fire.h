#pragma once

#include "Minion.h"

class Fire final : public Minion
{
public:
    Fire(float xPosToUse, float yPosToUse, int toYPosToUse);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void minionPhysics() override;

private:
    // -- minionState, 0 = Alive, -1 = Dead

    int toYPos;
};
