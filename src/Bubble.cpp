#include "Bubble.h"
#include "Core.h"
#include "CFG.h"

/* ******************************************** */

Bubble::Bubble(int iXPosToUse, int iYPosToUse)
{
    iXPos = iXPosToUse;
    iYPos = iYPosToUse;

    bDestoy = false;

    iBlockID = 96;
}

Bubble::~Bubble() {}

/* ******************************************** */

void Bubble::Update()
{
    if (iYPos < CCFG::GAME_HEIGHT - 12 * 32 - 8)
    {
        bDestoy = true;
    }
    else
    {
        iYPos -= 1;
    }
}

void Bubble::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(rR, (int) (iXPos + CCore::getMap()->getXPos()), iYPos);
}

/* ******************************************** */

int Bubble::getBlockID()
{
    return iBlockID;
}

bool Bubble::getDestroy()
{
    return bDestoy;
}