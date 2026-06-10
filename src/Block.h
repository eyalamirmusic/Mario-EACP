#pragma once

#include "IMG.h"
#include "Sprite.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

/* ******************************************** */

class Block
{
public:
    Block();
    Block(int blockIDToUse,
          Sprite* spriteToUse,
          bool collisionToUse,
          bool deathToUse,
          bool useToUse,
          bool visibleToUse);

    void Draw(SDL_Renderer& renderer, int offsetX, int offsetY);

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
