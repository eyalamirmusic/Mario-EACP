#include "Flag.h"
#include "Core.h"

/* ******************************************** */

Flag::Flag(int iXPosToUse, int iYPosToUse)
{
    iXPos = iXPosToUse;
    iYPos = iYPosToUse;

    iYTextPos = CCFG::GAME_HEIGHT - 3 * 32;
    iPoints = -1;

    iBlockID =
        CCore::getMap()->getLevelType() == 4 || CCore::getMap()->getLevelType() == 3
            ? 168
            : 42;

    castleFlagExtraXPos = castleFlagY = 0;
}

Flag::~Flag() {}

/* ******************************************** */

void Flag::Update()
{
    iYPos += 4;
    iYTextPos -= 4;
}

void Flag::UpdateCastleFlag()
{
    if (castleFlagY <= 56)
        castleFlagY += 2;
}

void Flag::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(rR, (int) (iXPos + CCore::getMap()->getXPos()), iYPos);

    if (iPoints > 0)
    {
        CCFG::getText()->Draw(rR,
                              std::to_string(iPoints),
                              (int) (iXPos + CCore::getMap()->getXPos() + 42),
                              iYTextPos - 22,
                              8,
                              16);
    }
}

void Flag::DrawCastleFlag(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(rR,
               (int) (iXPos + CCore::getMap()->getXPos() + castleFlagExtraXPos
                      + 7 * 32 - 14),
               CCFG::GAME_HEIGHT + 14 - 6 * 32 - castleFlagY);
}

/* ******************************************** */