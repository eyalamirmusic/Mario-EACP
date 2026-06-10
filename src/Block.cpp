#include "Block.h"

/* ******************************************** */

Block::Block() {}

Block::Block(int blockIDToUse,
             Sprite* spriteToUse,
             bool collisionToUse,
             bool deathToUse,
             bool useToUse,
             bool visibleToUse)
{
    blockID = blockIDToUse;
    sprite = spriteToUse;
    collision = collisionToUse;
    death = deathToUse;
    use = useToUse;
    visible = visibleToUse;
}

/* ******************************************** */

void Block::Draw(SDL_Renderer& renderer, int offsetX, int offsetY)
{
    sprite->getTexture()->Draw(renderer, offsetX, offsetY);
}

/* ******************************************** */

int Block::getBlockID()
{
    return blockID;
}

void Block::setBlockID(int blockIDToUse)
{
    blockID = blockIDToUse;
}

Sprite* Block::getSprite()
{
    return sprite;
}

bool Block::getCollision()
{
    return collision;
}

bool Block::getDeath()
{
    return death;
}

bool Block::getUse()
{
    return use;
}

bool Block::getVisible()
{
    return visible;
}