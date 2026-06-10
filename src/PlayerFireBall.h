#pragma once

#include "Minion.h"

class PlayerFireBall : public Minion
{
public:
    PlayerFireBall(int X, int Y, bool moveDirectionToUse);
    ~PlayerFireBall();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void updateXPos();

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void collisionWithAnotherUnit();

    void collisionEffect();

    void setMinionState(int minionState);

private:
    bool bDestroy;
    int destroyFrameID;
};
