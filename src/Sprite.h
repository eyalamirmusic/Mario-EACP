#pragma once

#include "IMG.h"
#include <string>
#include <vector>

class Sprite
{
public:
    Sprite();
    Sprite(SDL_Renderer* rR,
           std::vector<std::string> tSprite,
           std::vector<unsigned int> iDelayToUse,
           bool bRotateToUse);
    ~Sprite();

    void Update();

    /* ----- get & set ----- */
    CIMG* getTexture();
    CIMG* getTexture(int iID);

private:
    std::vector<CIMG*> tSprite;
    std::vector<unsigned int> iDelay;

    bool bRotate;

    int iCurrentFrame;
    int iStartFrame;
    int iEndFrame;

    unsigned long lTimePassed;
};
