#pragma once

#include "Minion.h"

class Lakito : public Minion
{
public:
    Lakito(int xPos, int yPos, int maxXPosToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

private:
    int maxXPos;
    bool end = false;

    bool followPlayer = false;

    int nextSpikeyFrameID = 128;
};
