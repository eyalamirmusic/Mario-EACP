#pragma once

#include "Minion.h"

class PlayerFireBall : public Minion
{
public:
    PlayerFireBall(int X, int Y, bool moveDirectionToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void updateXPos();

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void collisionWithAnotherUnit();

    void collisionEffect();

    void setMinionState(int minionState);

private:
    bool destroy = false;
    int destroyFrameID = 15;
};
