#include "Sprite.h"

/* ******************************************** */

Sprite::Sprite() {}

Sprite::Sprite(SDL_Renderer* rR,
               std::vector<std::string> sSprite,
               std::vector<unsigned int> iDelayToUse,
               bool bRotateToUse)
{
    iDelay = iDelayToUse;
    bRotate = bRotateToUse;

    iCurrentFrame = 0;
    iStartFrame = 0;
    iEndFrame = sSprite.size() - 1;

    for (int i = 0; i < iEndFrame + 1; i++)
    {
        tSprite.push_back(new CIMG(sSprite[i], rR));
    }

    lTimePassed = 0;
}

Sprite::~Sprite()
{
    for (std::vector<CIMG*>::iterator i = tSprite.begin(); i != tSprite.end(); i++)
    {
        delete (*i);
    }
}

/* ******************************************** */

void Sprite::Update()
{
    if (SDL_GetTicks() - iDelay[iCurrentFrame] > lTimePassed)
    {
        lTimePassed = SDL_GetTicks();

        if (iCurrentFrame == iEndFrame)
        {
            iCurrentFrame = 0;
        }
        else
        {
            ++iCurrentFrame;
        }
    }
}

/* ******************************************** */

CIMG* Sprite::getTexture()
{
    return tSprite[iCurrentFrame];
}

CIMG* Sprite::getTexture(int iID)
{
    return tSprite[iID];
}