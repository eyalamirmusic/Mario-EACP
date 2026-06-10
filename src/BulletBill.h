#pragma once

#include "Minion.h"

class BulletBill : public Minion
{
private:
public:
    BulletBill(int iXPos, int iYPos, bool moveDirectionToUse, int minionStateToUse);
    ~BulletBill();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);
};
