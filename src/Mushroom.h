#pragma once

#include "Minion.h"

class Mushroom : public Minion
{
public:
    Mushroom(int xPos, int yPos, bool powerUPToUse, int xToUse, int yToUse);

    void Update();
    bool updateMinion();

    void Draw(SDL_Renderer& renderer, CIMG* img);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inSpawnState = true;
    int inSpawnY = 30;
    bool powerUP;
    int x, y; // inSpawnState draw Block
};
