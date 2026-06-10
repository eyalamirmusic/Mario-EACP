#include "MapLevel.h"

/* ******************************************** */

MapLevel::MapLevel(int blockIDToUse)
{
    blockID = blockIDToUse;
}

/* ******************************************** */

void MapLevel::startBlockAnimation()
{
    blockAnimation = true;
    yPos = 0;
    yDirection = true;
}

int MapLevel::updateYPos()
{
    if (blockAnimation)
    {
        if (yDirection)
        {
            if (yPos < 10)
            {
                if (yPos < 5)
                {
                    yPos += 2;
                }
                else
                {
                    yPos += 1;
                }
            }
            else
            {
                yDirection = false;
            }
        }
        else
        {
            if (yPos > 0)
            {
                if (yPos > 5)
                {
                    yPos -= 2;
                }
                else
                {
                    yPos -= 1;
                }
            }
            else
            {
                blockAnimation = false;
            }
        }
    }

    return yPos;
}

/* ******************************************** */

int MapLevel::getBlockID()
{
    return blockID;
}

void MapLevel::setBlockID(int blockIDToUse)
{
    blockID = blockIDToUse;
}

int MapLevel::getYPos()
{
    return yPos;
}

int MapLevel::getNumOfUse()
{
    return numOfUse;
}

void MapLevel::setNumOfUse(int numOfUseToUse)
{
    numOfUse = numOfUseToUse;
}

bool MapLevel::getSpawnMushroom()
{
    return spawnMushroom;
}

void MapLevel::setSpawnMushroom(bool spawnMushroomToUse)
{
    spawnMushroom = spawnMushroomToUse;
}

bool MapLevel::getPowerUP()
{
    return powerUP;
}

void MapLevel::setPowerUP(bool powerUPToUse)
{
    powerUP = powerUPToUse;
}

bool MapLevel::getSpawnStar()
{
    return spawnStar;
}

void MapLevel::setSpawnStar(bool spawnStarToUse)
{
    spawnStar = spawnStarToUse;
}