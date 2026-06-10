#include "MapLevel.h"

/* ******************************************** */

MapLevel::MapLevel() {}

MapLevel::MapLevel(int iBlockIDToUse)
{
    iBlockID = iBlockIDToUse;

    iNumOfUse = 0;

    blockAnimation = false;
    iYPos = 0;
    bYDirection = true;

    spawnMushroom = false;
    spawnStar = false;

    powerUP = true;
}

MapLevel::~MapLevel() {}

/* ******************************************** */

void MapLevel::startBlockAnimation()
{
    blockAnimation = true;
    iYPos = 0;
    bYDirection = true;
}

int MapLevel::updateYPos()
{
    if (blockAnimation)
    {
        if (bYDirection)
        {
            if (iYPos < 10)
            {
                if (iYPos < 5)
                {
                    iYPos += 2;
                }
                else
                {
                    iYPos += 1;
                }
            }
            else
            {
                bYDirection = false;
            }
        }
        else
        {
            if (iYPos > 0)
            {
                if (iYPos > 5)
                {
                    iYPos -= 2;
                }
                else
                {
                    iYPos -= 1;
                }
            }
            else
            {
                blockAnimation = false;
            }
        }
    }

    return iYPos;
}

/* ******************************************** */

int MapLevel::getBlockID()
{
    return iBlockID;
}

void MapLevel::setBlockID(int iBlockIDToUse)
{
    iBlockID = iBlockIDToUse;
}

int MapLevel::getYPos()
{
    return iYPos;
}

int MapLevel::getNumOfUse()
{
    return iNumOfUse;
}

void MapLevel::setNumOfUse(int iNumOfUseToUse)
{
    iNumOfUse = iNumOfUseToUse;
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