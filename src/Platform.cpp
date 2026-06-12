#include "Platform.h"

#include "CFG.h"
#include "Core.h"
#include "Grid.h"

Platform::Platform(int sizeToUse,
                   int typeToUse,
                   int xStartToUse,
                   int xEndToUse,
                   int yStartToUse,
                   int yEndToUse,
                   float xPosToUse,
                   float yPosToUse,
                   bool directionToUse,
                   int seesawPlatformIDToUse)
{
    size = sizeToUse;
    type = static_cast<PlatformType>(typeToUse);
    xStart = xStartToUse;
    xEnd = xEndToUse;
    yStart = yStartToUse;
    yEnd = yEndToUse;
    pos = {xPosToUse, yPosToUse};

    direction = directionToUse;
    seesawPlatformID = seesawPlatformIDToUse;

    if (type == PlatformType::Seesaw)
    {
        xStart = (int) yPosToUse;
    }
}

void Platform::update()
{
    switch (type)
    {
        case PlatformType::MovesBottom:
            if (pos.y > (float)yEnd)
            {
                pos.y = (float) yStart;
            }
            else
            {
                pos.y += 2;
            }
            break;
        case PlatformType::MovesTop:
            if (pos.y < (float)yStart)
            {
                pos.y = (float) yEnd;
            }
            else
            {
                pos.y -= 2;
            }
            break;
        case PlatformType::MovesTopAndBottom: // -- TOP & BOT
            if (direction)
            {
                if (pos.y < (float)yStart)
                {
                    direction = false;
                }
                else if (pos.y < (float)yStart + Grid::TileSize)
                {
                    pos.y -= 1;
                }
                else
                {
                    pos.y -= 2;
                }
            }
            else
            {
                if (pos.y > (float)yEnd)
                {
                    direction = true;
                }
                else if (pos.y > (float)yEnd - Grid::TileSize)
                {
                    pos.y += 1;
                }
                else
                {
                    pos.y += 2;
                }
            }
            break;
        case PlatformType::MovesLeftRight: // -- LEFT & RIGHT
            if (direction)
            {
                if (pos.x > (float)xEnd)
                {
                    direction = false;
                }
                else if (pos.x < (float)xStart + Grid::HalfTile || pos.x + Grid::HalfTile > (float)xEnd)
                {
                    pos.x += 0.5f;
                }
                else
                {
                    pos.x += 1;
                }
            }
            else
            {
                if (pos.x < (float)xStart)
                {
                    direction = true;
                }
                else if (pos.x - Grid::HalfTile < (float)xStart || pos.x + Grid::HalfTile > (float)xEnd)
                {
                    pos.x -= 0.5f;
                }
                else
                {
                    pos.x -= 1;
                }
            }
            break;
        case PlatformType::Bonus:
            if (pos.x > (float)xEnd)
            {
                size = 0;
            }
            else if (ON)
            {
                pos.x += 3;
            }
            break;
        case PlatformType::FallingSeesaw:
            if (pos.y < (float)Game::getGameState().gameHeight + Grid::TileSize)
            {
                pos.y += 4;
            }
            break;
        default:
            break;
    }
}

void Platform::draw(Renderer& renderer)
{
    if (type == PlatformType::Seesaw || type == PlatformType::FallingSeesaw)
    { // -- xStart = YPos 2
        for (int i = 1; i < (xStart - yEnd) / Grid::HalfTile + 2; i++)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getCurrentLevelID() == 22 ? 165 : 135)
                ->getSprite()
                ->getTexture()
                ->draw(renderer,
                       (int) (xEnd + (int) CCore::getMap().getPos().x
                              + (size * 8) / 2 + Grid::HalfTile - (size / 2 % 2 == 0 ? 8 : 0)),
                       (int) (xStart - Grid::HalfTile * i));
        }
    }

    for (int i = 0; i < size; i++)
    {
        CCore::getMap()
            .getBlock(type != PlatformType::Bonus ? 74 : 126)
            ->draw(renderer,
                   (int) pos.x + i * Grid::HalfTile + (int) CCore::getMap().getPos().x,
                   (int) pos.y);
    }
}

float Platform::getMoveX()
{
    switch (type)
    {
        case PlatformType::MovesLeftRight:
            if (direction)
            {
                if (pos.x < (float)xStart + Grid::HalfTile || pos.x + Grid::HalfTile > (float)xEnd)
                {
                    return 0.5f;
                }
                else
                {
                    return 1;
                }
            }
            else
            {
                if (pos.x - Grid::HalfTile < (float)xStart || pos.x + Grid::HalfTile > (float)xEnd)
                {
                    return -0.5f;
                }
                else
                {
                    return -1;
                }
            }
            break;
        case PlatformType::Bonus:
            return 3;
        default:
            break;
    }

    return 0;
}

int Platform::getMoveY()
{
    switch (type)
    {
        case PlatformType::MovesBottom:
            return 2;
        case PlatformType::MovesTop:
            return -2;
        case PlatformType::MovesTopAndBottom:
            if (direction)
            {
                if (pos.y < (float)yStart + Grid::TileSize)
                {
                    return -1;
                }
                else
                {
                    return -2;
                }
            }
            else
            {
                if (pos.y > (float)yEnd - Grid::TileSize)
                {
                    return 1;
                }
                else
                {
                    return 2;
                }
            }
        case PlatformType::Falling:
            return 2;
        case PlatformType::Seesaw:
            return 2;
        case PlatformType::FallingSeesaw:
            return 4;
        default:
            break;
    }

    return 0;
}

void Platform::moveY()
{
    switch (type)
    {
        case PlatformType::Falling:
            pos.y += 2;
            break;
        case PlatformType::Seesaw:
            pos.y += 2;
            xStart = (int) pos.y;
            CCore::getMap().getPlatform(seesawPlatformID)->moveYReverse();
            if (pos.y < (float)yEnd)
            {
                type = PlatformType::FallingSeesaw;
                CCore::getMap().getPlatform(seesawPlatformID)->setTypeID(PlatformType::FallingSeesaw);
            }
            break;
        default:
            break;
    }
}

void Platform::moveYReverse()
{
    switch (type)
    {
        case PlatformType::Seesaw:
            pos.y -= 2;
            xStart = (int) pos.y;
            if (pos.y < (float)yEnd)
            {
                type = PlatformType::FallingSeesaw;
                CCore::getMap().getPlatform(seesawPlatformID)->setTypeID(PlatformType::FallingSeesaw);
            }
            break;
        default:
            break;
    }
}

int Platform::getSize()
{
    return size;
}

void Platform::setTypeID(PlatformType typeToUse)
{
    type = typeToUse;
}

Platform::PlatformType Platform::getTypeID()
{
    return type;
}

void Platform::turnON()
{
    ON = true;
}