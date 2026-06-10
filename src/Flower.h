#pragma once

#include "Minion.h"

class Flower final : public Minion
{
public:
    Flower(int xPos, int yPos, int xToUse, int yToUse);

    void update() override;
    bool updateMinion() override;

    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;

private:
    bool inSpawnState = true;
    int inSpawnY = 32;
    int x, y; // inSpawnState draw Block
};
