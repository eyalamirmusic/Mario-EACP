#include "Bubble.h"
#include "Core.h"
#include "CFG.h"

Bubble::Bubble(int xPosToUse, int yPosToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
}

void Bubble::update()
{
    if (pos.y < Game::getGameState().gameHeight - 12 * 32 - 8)
    {
        destoy = true;
    }
    else
    {
        pos.y -= 1;
    }
}

void Bubble::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, (int) (pos.x + CCore::getMap().getPos().x), pos.y);
}

int Bubble::getBlockID()
{
    return blockID;
}

bool Bubble::getDestroy()
{
    return destoy;
}