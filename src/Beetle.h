#pragma once

#include "Minion.h"

class Beetle : public Minion
{
private:
public:
    Beetle(int xPos, int yPos, bool moveDirectionToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void collisionWithPlayer(bool TOP);

    void collisionEffect();

    void setMinionState(int minionState);
};
