#include "Flag.h"
#include "Core.h"
#include "Grid.h"

Flag::Flag(Vector2 posToUse)
    : pos(posToUse)
{
    yTextPos = Game::getGameState().gameHeight - 3 * Grid::TileSize;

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
    img->draw(renderer, (int) ((float)pos.x + CCore::getMap().getPos().x), pos.y);

    if (points > 0)
    {
        Game::getText().draw(renderer,
                             std::to_string(points),
                             (int) ((float)pos.x + CCore::getMap().getPos().x + 42),
                             yTextPos - 22,
                             8,
                             16);
    }
}

void Flag::drawCastleFlag(Renderer& renderer, CIMG* img)
{
    img->draw(renderer,
              (int) ((float)pos.x + CCore::getMap().getPos().x + (float)castleFlagExtraXPos
                     + 7 * Grid::TileSize - 14),
              Game::getGameState().gameHeight + 14 - 6 * Grid::TileSize - castleFlagY);
}
