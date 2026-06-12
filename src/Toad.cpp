#include "Toad.h"
#include "Core.h"

Toad::Toad(int x, int y, bool peach)
{
    pos.x = (float) x;
    pos.y = (float) y;

    moveSpeed = 0;
    collisionOnlyWithPlayer = true;

    minionSpawned = true;
    blockID = peach ? 27 : 26;

    hitBoxX = 32;
    hitBoxY = 48;
}

void Toad::update() {}
void Toad::minionPhysics() {}

void Toad::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer,
              (int) (pos.x + CCore::getMap().getPos().x),
              (int) pos.y,
              !moveDirection);
}

void Toad::collisionWithPlayer(bool) {}

void Toad::setMinionState(int) {}