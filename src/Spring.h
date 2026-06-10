#pragma once

#include "Minion.h"

class Spring : public Minion
{
public:
    Spring(int xPos, int yPos);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inAnimation = false;
    int nextFrameID = 4;

    bool extraJump;
};
