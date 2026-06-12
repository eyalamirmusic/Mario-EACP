#include "Block.h"

Block::Block() {}

Block::Block(int blockIDToUse, Sprite* spriteToUse, BlockFlags flagsToUse)
{
    blockID = blockIDToUse;
    sprite = spriteToUse;
    collision = hasFlag(flagsToUse, BlockFlags::Collision);
    death = hasFlag(flagsToUse, BlockFlags::Death);
    use = hasFlag(flagsToUse, BlockFlags::Use);
    visible = hasFlag(flagsToUse, BlockFlags::Visible);
}

void Block::draw(Renderer& renderer, int offsetX, int offsetY)
{
    sprite->getTexture()->draw(renderer, offsetX, offsetY);
}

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