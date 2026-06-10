#include "Block.h"

/* ******************************************** */

Block::Block() {}

Block::Block(int iBlockIDToUse,
             Sprite* sSpriteToUse,
             bool bCollisionToUse,
             bool bDeathToUse,
             bool bUseToUse,
             bool bVisibleToUse)
{
    iBlockID = iBlockIDToUse;
    sSprite = sSpriteToUse;
    bCollision = bCollisionToUse;
    bDeath = bDeathToUse;
    bUse = bUseToUse;
    bVisible = bVisibleToUse;
}

Block::~Block()
{
    delete sSprite;
}

/* ******************************************** */

void Block::Draw(SDL_Renderer* rR, int iOffsetX, int iOffsetY)
{
    sSprite->getTexture()->Draw(rR, iOffsetX, iOffsetY);
}

/* ******************************************** */

int Block::getBlockID()
{
    return iBlockID;
}

void Block::setBlockID(int iBlockIDToUse)
{
    iBlockID = iBlockIDToUse;
}

Sprite* Block::getSprite()
{
    return sSprite;
}

bool Block::getCollision()
{
    return bCollision;
}

bool Block::getDeath()
{
    return bDeath;
}

bool Block::getUse()
{
    return bUse;
}

bool Block::getVisible()
{
    return bVisible;
}