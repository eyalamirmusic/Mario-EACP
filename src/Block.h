#pragma once

#include "IMG.h"
#include "Sprite.h"

/* ******************************************** */

class Block
{
public:
    Block();
    Block(int iBlockIDToUse,
          Sprite* sSpriteToUse,
          bool bCollisionToUse,
          bool bDeathToUse,
          bool bUseToUse,
          bool bVisibleToUse);
    ~Block();

    void Draw(SDL_Renderer* rR, int iOffsetX, int iOffsetY);

    /* ----- get & set ----- */
    int getBlockID();
    void setBlockID(int iID);

    Sprite* getSprite();
    bool getCollision();
    bool getDeath();
    bool getUse();
    bool getVisible();

private:
    Sprite* sSprite;

    int iBlockID;

    bool bCollision;
    bool bDeath;
    bool bUse;
    bool bVisible;
};
