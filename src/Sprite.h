#pragma once

#include "IMG.h"
#include <string>
#include <ea_data_structures/Structures/Vector.h>
#include <ea_data_structures/Structures/OwnedVector.h>

class Sprite
{
public:
    Sprite();
    Sprite(SDL_Renderer& renderer,
           EA::Vector<std::string> spriteNames,
           EA::Vector<unsigned int> delayToUse,
           bool rotateToUse);

    void update();

    /* ----- get & set ----- */
    CIMG* getTexture();
    CIMG* getTexture(int id);

private:
    EA::OwnedVector<CIMG> sprite;
    EA::Vector<unsigned int> delay;

    bool rotate;

    int currentFrame = 0;
    int endFrame;

    unsigned long timePassed = 0;
};
