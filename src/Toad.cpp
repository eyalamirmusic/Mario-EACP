#include "Toad.h"
#include "Core.h"

/* ******************************************** */

Toad::Toad(int xPos, int yPos, bool peach)
{
    xPos = (float) xPos;
    yPos = (float) yPos;

    moveSpeed = 0;
    collisionOnlyWithPlayer = true;

    minionSpawned = true;
    blockID = peach ? 27 : 26;

    hitBoxX = 32;
    hitBoxY = 48;
}

/* ******************************************** */

void Toad::Update() {}
void Toad::minionPhysics() {}

void Toad::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer,
              (int) (xPos + CCore::getMap().getXPos()),
              (int) yPos,
              !moveDirection);
}

/* ******************************************** */

void Toad::collisionWithPlayer(bool TOP) {}

void Toad::setMinionState(int minionState) {}