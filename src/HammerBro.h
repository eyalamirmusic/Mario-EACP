#pragma once

#include "Minion.h"

class HammerBro : public Minion
{
public:
    HammerBro(int iXPos, int iYPos);
    ~HammerBro();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void collisionEffect();

private:
    bool moveDIR;
    float moveDistance;

    int nextJumpFrameID;
    bool newY; // true = UP, false = DOWN

    int hammerID;
    int nextHammerFrameID;
};
