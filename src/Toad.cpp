#include "Toad.h"
#include "Core.h"

/* ******************************************** */

Toad::Toad(int iXPos, int iYPos, bool peach)
{
    fXPos = (float) iXPos;
    fYPos = (float) iYPos;

    moveSpeed = 0;
    collisionOnlyWithPlayer = true;

    minionSpawned = true;
    iBlockID = peach ? 27 : 26;

    iHitBoxX = 32;
    iHitBoxY = 48;
}

Toad::~Toad() {}

/* ******************************************** */

void Toad::Update() {}
void Toad::minionPhysics() {}

void Toad::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(
        rR, (int) (fXPos + CCore::getMap()->getXPos()), (int) fYPos, !moveDirection);
}

/* ******************************************** */

void Toad::collisionWithPlayer(bool TOP) {}

void Toad::setMinionState(int minionState) {}