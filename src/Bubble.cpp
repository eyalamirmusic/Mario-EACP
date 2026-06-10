#include "Bubble.h"
#include "Core.h"
#include "CFG.h"

/* ******************************************** */

Bubble::Bubble(int xPosToUse, int yPosToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;
}

/* ******************************************** */

void Bubble::update()
{
    if (yPos < CCFG::GAME_HEIGHT - 12 * 32 - 8)
    {
        destoy = true;
    }
    else
    {
        yPos -= 1;
    }
}

void Bubble::draw(SDL_Renderer& renderer, CIMG* img)
{
    img->draw(renderer, (int) (xPos + CCore::getMap().getXPos()), yPos);
}

/* ******************************************** */

int Bubble::getBlockID()
{
    return blockID;
}

bool Bubble::getDestroy()
{
    return destoy;
}