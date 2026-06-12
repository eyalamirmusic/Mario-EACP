#include "Platform.h"

#include "CFG.h"
#include "Core.h"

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
    type = typeToUse;
    xStart = xStartToUse;
    xEnd = xEndToUse;
    yStart = yStartToUse;
    yEnd = yEndToUse;
    pos.x = xPosToUse;
    pos.y = yPosToUse;

    direction = directionToUse;
    seesawPlatformID = seesawPlatformIDToUse;

    if (typeToUse == 6)
    {
        xStart = (int) yPosToUse;
    }
}

void Platform::update()
{
    switch (type)
    {
        case 0:
            if (pos.y > yEnd)
            {
                pos.y = (float) yStart;
            }
            else
            {
                pos.y += 2;
            }
            break;
        case 1:
            if (pos.y < yStart)
            {
                pos.y = (float) yEnd;
            }
            else
            {
                pos.y -= 2;
            }
            break;
        case 2: // -- TOP & BOT
            if (direction)
            {
                if (pos.y < yStart)
                {
                    direction = false;
                }
                else if (pos.y < yStart + 32)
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
                if (pos.y > yEnd)
                {
                    direction = true;
                }
                else if (pos.y > yEnd - 32)
                {
                    pos.y += 1;
                }
                else
                {
                    pos.y += 2;
                }
            }
            break;
        case 3: // -- LEFT & RIGHT
            if (direction)
            {
                if (pos.x > xEnd)
                {
                    direction = false;
                }
                else if (pos.x < xStart + 16 || pos.x + 16 > xEnd)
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
                if (pos.x < xStart)
                {
                    direction = true;
                }
                else if (pos.x - 16 < xStart || pos.x + 16 > xEnd)
                {
                    pos.x -= 0.5f;
                }
                else
                {
                    pos.x -= 1;
                }
            }
            break;
        case 4:
            if (pos.x > xEnd)
            {
                size = 0;
            }
            else if (ON)
            {
                pos.x += 3;
            }
            break;
        case 7:
            if (pos.y < Game::getGameState().gameHeight + 32)
            {
                pos.y += 4;
            }
            break;
    }
}

void Platform::draw(Renderer& renderer)
{
    if (type == 6 || type == 7)
    { // -- xStart = YPos 2
        for (int i = 1; i < (xStart - yEnd) / 16 + 2; i++)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getCurrentLevelID() == 22 ? 165 : 135)
                ->getSprite()
                ->getTexture()
                ->draw(renderer,
                       (int) (xEnd + (int) CCore::getMap().getXPos() + (size * 8) / 2
                              + 16 - (size / 2 % 2 == 0 ? 8 : 0)),
                       (int) (xStart - 16 * i));
        }
    }

    for (int i = 0; i < size; i++)
    {
        CCore::getMap()
            .getBlock(type != 4 ? 74 : 126)
            ->draw(renderer,
                   (int) pos.x + i * 16 + (int) CCore::getMap().getXPos(),
                   (int) pos.y);
    }
}

float Platform::getMoveX()
{
    switch (type)
    {
        case 3:
            if (direction)
            {
                if (pos.x < xStart + 16 || pos.x + 16 > xEnd)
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
                if (pos.x - 16 < xStart || pos.x + 16 > xEnd)
                {
                    return -0.5f;
                }
                else
                {
                    return -1;
                }
            }
            break;
        case 4:
            return 3;
    }

    return 0;
}

int Platform::getMoveY()
{
    switch (type)
    {
        case 0:
            return 2;
        case 1:
            return -2;
        case 2:
            if (direction)
            {
                if (pos.y < yStart + 32)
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
                if (pos.y > yEnd - 32)
                {
                    return 1;
                }
                else
                {
                    return 2;
                }
            }
        case 5:
            return 2;
        case 6:
            return 2;
        case 7:
            return 4;
    }

    return 0;
}

void Platform::moveY()
{
    switch (type)
    {
        case 5:
            pos.y += 2;
            break;
        case 6:
            pos.y += 2;
            xStart = (int) pos.y;
            CCore::getMap().getPlatform(seesawPlatformID)->moveYReverse();
            if (pos.y < yEnd)
            {
                type = 7;
                CCore::getMap().getPlatform(seesawPlatformID)->setTypeID(7);
            }
            break;
    }
}

void Platform::moveYReverse()
{
    switch (type)
    {
        case 6:
            pos.y -= 2;
            xStart = (int) pos.y;
            if (pos.y < yEnd)
            {
                type = 7;
                CCore::getMap().getPlatform(seesawPlatformID)->setTypeID(7);
            }
            break;
    }
}

int Platform::getXPos()
{
    return (int) pos.x;
}

int Platform::getYPos()
{
    return (int) pos.y;
}

int Platform::getSize()
{
    return size;
}

void Platform::setTypeID(int typeToUse)
{
    type = typeToUse;
}

int Platform::getTypeID()
{
    return type;
}

void Platform::turnON()
{
    ON = true;
}