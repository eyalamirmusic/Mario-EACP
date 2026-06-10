#pragma once

#include "Minion.h"

// ----- Base for power-ups that rise out of a block when spawned
class PowerUp : public Minion
{
protected:
    void updateSpawnAnimation();
    void drawSpawnBlock(SDL_Renderer& renderer, int xOffset, int yOffset);

    bool inSpawnState = true;
    int inSpawnY = 30;
    int x, y; // inSpawnState draw Block
};
