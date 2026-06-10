#pragma once

#include "PowerUp.h"

class Mushroom final : public PowerUp
{
public:
    Mushroom(int xPos, int yPos, bool powerUPToUse, int xToUse, int yToUse);

    void update() override;
    bool updateMinion() override;

    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;

private:
    bool powerUP;
};
