#include "Flag.h"
#include "Core.h"

/* ******************************************** */

Flag::Flag(int xPosToUse, int yPosToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;

    yTextPos = CCFG::GAME_HEIGHT - 3 * 32;

    blockID =
        CCore::getMap().getLevelType() == 4 || CCore::getMap().getLevelType() == 3
            ? 168
            : 42;
}

/* ******************************************** */

void Flag::Update()
{
    yPos += 4;
    yTextPos -= 4;
}

void Flag::UpdateCastleFlag()
{
    if (castleFlagY <= 56)
        castleFlagY += 2;
}

void Flag::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer, (int) (xPos + CCore::getMap().getXPos()), yPos);

    if (points > 0)
    {
        CCFG::getText().Draw(renderer,
                             std::to_string(points),
                             (int) (xPos + CCore::getMap().getXPos() + 42),
                             yTextPos - 22,
                             8,
                             16);
    }
}

void Flag::DrawCastleFlag(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(
        renderer,
        (int) (xPos + CCore::getMap().getXPos() + castleFlagExtraXPos + 7 * 32 - 14),
        CCFG::GAME_HEIGHT + 14 - 6 * 32 - castleFlagY);
}

/* ******************************************** */