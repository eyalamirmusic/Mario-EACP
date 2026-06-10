#include "Platform.h"

#include "CFG.h"
#include "Core.h"

/* ******************************************** */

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
    xPos = xPosToUse;
    yPos = yPosToUse;

    direction = directionToUse;
    seesawPlatformID = seesawPlatformIDToUse;

    if (typeToUse == 6)
    {
        xStart = (int) yPosToUse;
    }
}

/* ******************************************** */

void Platform::Update()
{
    switch (type)
    {
        case 0:
            if (yPos > yEnd)
            {
                yPos = (float) yStart;
            }
            else
            {
                yPos += 2;
            }
            break;
        case 1:
            if (yPos < yStart)
            {
                yPos = (float) yEnd;
            }
            else
            {
                yPos -= 2;
            }
            break;
        case 2: // -- TOP & BOT
            if (direction)
            {
                if (yPos < yStart)
                {
                    direction = false;
                }
                else if (yPos < yStart + 32)
                {
                    yPos -= 1;
                }
                else
                {
                    yPos -= 2;
                }
            }
            else
            {
                if (yPos > yEnd)
                {
                    direction = true;
                }
                else if (yPos > yEnd - 32)
                {
                    yPos += 1;
                }
                else
                {
                    yPos += 2;
                }
            }
            break;
        case 3: // -- LEFT & RIGHT
            if (direction)
            {
                if (xPos > xEnd)
                {
                    direction = false;
                }
                else if (xPos < xStart + 16 || xPos + 16 > xEnd)
                {
                    xPos += 0.5f;
                }
                else
                {
                    xPos += 1;
                }
            }
            else
            {
                if (xPos < xStart)
                {
                    direction = true;
                }
                else if (xPos - 16 < xStart || xPos + 16 > xEnd)
                {
                    xPos -= 0.5f;
                }
                else
                {
                    xPos -= 1;
                }
            }
            break;
        case 4:
            if (xPos > xEnd)
            {
                size = 0;
            }
            else if (ON)
            {
                xPos += 3;
            }
            break;
        case 7:
            if (yPos < CCFG::GAME_HEIGHT + 32)
            {
                yPos += 4;
            }
            break;
    }
}

void Platform::Draw(SDL_Renderer& renderer)
{
    if (type == 6 || type == 7)
    { // -- xStart = YPos 2
        for (int i = 1; i < (xStart - yEnd) / 16 + 2; i++)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getCurrentLevelID() == 22 ? 165 : 135)
                ->getSprite()
                ->getTexture()
                ->Draw(renderer,
                       (int) (xEnd + (int) CCore::getMap().getXPos() + (size * 8) / 2
                              + 16 - (size / 2 % 2 == 0 ? 8 : 0)),
                       (int) (xStart - 16 * i));
        }
    }

    for (int i = 0; i < size; i++)
    {
        CCore::getMap()
            .getBlock(type != 4 ? 74 : 126)
            ->Draw(renderer,
                   (int) xPos + i * 16 + (int) CCore::getMap().getXPos(),
                   (int) yPos);
    }
}

/* ******************************************** */

float Platform::getMoveX()
{
    switch (type)
    {
        case 3:
            if (direction)
            {
                if (xPos < xStart + 16 || xPos + 16 > xEnd)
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
                if (xPos - 16 < xStart || xPos + 16 > xEnd)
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
                if (yPos < yStart + 32)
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
                if (yPos > yEnd - 32)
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
            yPos += 2;
            break;
        case 6:
            yPos += 2;
            xStart = (int) yPos;
            CCore::getMap().getPlatform(seesawPlatformID)->moveYReverse();
            if (yPos < yEnd)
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
            yPos -= 2;
            xStart = (int) yPos;
            if (yPos < yEnd)
            {
                type = 7;
                CCore::getMap().getPlatform(seesawPlatformID)->setTypeID(7);
            }
            break;
    }
}

/* ******************************************** */

int Platform::getXPos()
{
    return (int) xPos;
}

int Platform::getYPos()
{
    return (int) yPos;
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