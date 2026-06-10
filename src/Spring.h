#pragma once

#include "Minion.h"

class Spring : public Minion
{
public:
    Spring(int iXPos, int iYPos);
    ~Spring();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inAnimation;
    int nextFrameID;

    bool extraJump;
};
