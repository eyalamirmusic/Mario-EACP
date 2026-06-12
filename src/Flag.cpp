#include "Flag.h"
#include "Core.h"

Flag::Flag(int xPosToUse, int yPosToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;

    yTextPos = Game::getGameState().gameHeight - 3 * 32;

    blockID =
        CCore::getMap().getLevelType() == 4 || CCore::getMap().getLevelType() == 3
            ? 168
            : 42;
}

void Flag::update()
{
    pos.y += 4;
    yTextPos -= 4;
}

void Flag::updateCastleFlag()
{
    if (castleFlagY <= 56)
        castleFlagY += 2;
}

void Flag::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, (int) (pos.x + CCore::getMap().getPos().x), pos.y);

    if (points > 0)
    {
        Game::getText().draw(renderer,
                             std::to_string(points),
                             (int) (pos.x + CCore::getMap().getPos().x + 42),
                             yTextPos - 22,
                             8,
                             16);
    }
}

void Flag::drawCastleFlag(Renderer& renderer, CIMG* img)
{
    img->draw(renderer,
              (int) (pos.x + CCore::getMap().getPos().x + castleFlagExtraXPos
                     + 7 * 32 - 14),
              Game::getGameState().gameHeight + 14 - 6 * 32 - castleFlagY);
}
