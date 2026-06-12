#pragma once

#include "IMG.h"
#include "Sprite.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

// ----- Block behaviour flags, combinable with '|'. Each flag maps 1:1 to the
//       corresponding Block getter (getCollision/getDeath/getUse/getVisible).
enum class BlockFlags : unsigned
{
    None = 0,
    Collision = 1u << 0, // solid: entities collide with it
    Death = 1u << 1, // fatal to the player on contact (lava, ...)
    Use = 1u << 2, // reacts to being hit (?-block, brick, pipe, ...)
    Visible = 1u << 3, // drawn to the screen
};

constexpr BlockFlags operator|(BlockFlags a, BlockFlags b)
{
    return static_cast<BlockFlags>(static_cast<unsigned>(a)
                                   | static_cast<unsigned>(b));
}

constexpr bool hasFlag(BlockFlags set, BlockFlags flag)
{
    return (static_cast<unsigned>(set) & static_cast<unsigned>(flag)) != 0;
}

class Block
{
public:
    Block();
    Block(int blockIDToUse, Sprite* spriteToUse, BlockFlags flagsToUse);

    void draw(Renderer& renderer, int offsetX, int offsetY);

    /* ----- get & set ----- */
    int getBlockID();
    void setBlockID(int id);

    Sprite* getSprite();
    bool getCollision();
    bool getDeath();
    bool getUse();
    bool getVisible();

private:
    EA::OwningPointer<Sprite> sprite;

    int blockID;

    bool collision;
    bool death;
    bool use;
    bool visible;
};
