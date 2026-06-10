#pragma once

#include "IMG.h"
#include <string>
#include <vector>
#include <ea_data_structures/Structures/OwnedVector.h>

class Sprite
{
public:
    Sprite();
    Sprite(SDL_Renderer& renderer,
           std::vector<std::string> spriteNames,
           std::vector<unsigned int> delayToUse,
           bool rotateToUse);

    void Update();

    /* ----- get & set ----- */
    CIMG* getTexture();
    CIMG* getTexture(int id);

private:
    EA::OwnedVector<CIMG> sprite;
    std::vector<unsigned int> delay;

    bool rotate;

    int currentFrame = 0;
    int startFrame = 0;
    int endFrame;

    unsigned long timePassed = 0;
};
