#pragma once

#include "Minion.h"

class HammerBro : public Minion
{
public:
    HammerBro(int xPos, int yPos);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void collisionEffect();

private:
    bool moveDIR = true;
    float moveDistance = 16.0f;

    int nextJumpFrameID;
    bool newY = true; // true = UP, false = DOWN

    int hammerID = 0;
    int nextHammerFrameID = 65;
};
