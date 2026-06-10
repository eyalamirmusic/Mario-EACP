#pragma once

#include "Minion.h"

class Goombas : public Minion
{
private:
    // ----- MinionState, 0 = Alive, 1 = Dead, -1 = Destroy
public:
    Goombas(int x, int y, int blockIDToUse, bool moveDirectionToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionStateToUse);
};
