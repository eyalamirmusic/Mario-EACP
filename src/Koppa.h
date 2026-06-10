#pragma once

#include "Minion.h"

class Koppa : public Minion
{
public:
    Koppa(int iX,
          int iY,
          int minionStateToUse,
          bool moveDirectionToUse,
          int iBlockIDToUse);
    ~Koppa();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();
    void updateXPos();

    void collisionWithPlayer(bool TOP);
    void collisionEffect();

    void setMinionState(int minionStateToUse);

    void setMinion();

private:
    // ----- MinionState, 0 & 3 = Alive with wings, 1 = Alive, 2 = Dead, 4 = Dead animation, -1 = Destroy

    int iDistance;
    bool flyDirection; // -- minionState 3
};
