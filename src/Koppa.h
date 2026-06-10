#pragma once

#include "Minion.h"

class Koppa : public Minion
{
public:
    Koppa(int x,
          int y,
          int minionStateToUse,
          bool moveDirectionToUse,
          int blockIDToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();
    void updateXPos();

    void collisionWithPlayer(bool TOP);
    void collisionEffect();

    void setMinionState(int minionStateToUse);

    void setMinion();

private:
    // ----- MinionState, 0 & 3 = Alive with wings, 1 = Alive, 2 = Dead, 4 = Dead animation, -1 = Destroy

    int distance = 7 * 32;
    bool flyDirection; // -- minionState 3
};
