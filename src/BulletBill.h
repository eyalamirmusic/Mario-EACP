#pragma once

#include "Minion.h"

class BulletBill : public Minion
{
private:
public:
    BulletBill(int xPos, int yPos, bool moveDirectionToUse, int minionStateToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);
};
