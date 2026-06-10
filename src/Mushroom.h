#pragma once

#include "Minion.h"

class Mushroom final : public Minion
{
public:
    Mushroom(int xPos, int yPos, bool powerUPToUse, int xToUse, int yToUse);

    void update() override;
    bool updateMinion() override;

    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;

private:
    bool inSpawnState = true;
    int inSpawnY = 30;
    bool powerUP;
    int x, y; // inSpawnState draw Block
};
