#include "Bubble.h"
#include "Core.h"
#include "CFG.h"
#include "Grid.h"

Bubble::Bubble(Vector2 posToUse)
    : pos(posToUse)
{
}

void Bubble::update()
{
    if (pos.y < Game::getGameState().gameHeight - 12 * Grid::TileSize - 8)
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
    img->draw(renderer, (int) ((float)pos.x + CCore::getMap().getPos().x), pos.y);
}

int Bubble::getBlockID()
{
    return blockID;
}

bool Bubble::getDestroy()
{
    return destoy;
}