#include "Sprite.h"

/* ******************************************** */

Sprite::Sprite() {}

Sprite::Sprite(SDL_Renderer& renderer,
               EA::Vector<std::string> spriteNames,
               EA::Vector<unsigned int> delayToUse,
               bool rotateToUse)
{
    delay = delayToUse;
    rotate = rotateToUse;

    endFrame = spriteNames.size() - 1;

    for (const std::string& spriteName: spriteNames)
    {
        sprite.createNew(spriteName, renderer);
    }
}

/* ******************************************** */

void Sprite::update()
{
    if (SDL_GetTicks() - delay[currentFrame] > timePassed)
    {
        timePassed = SDL_GetTicks();

        if (currentFrame == endFrame)
        {
            currentFrame = 0;
        }
        else
        {
            ++currentFrame;
        }
    }
}

/* ******************************************** */

CIMG* Sprite::getTexture()
{
    return sprite[currentFrame];
}

CIMG* Sprite::getTexture(int id)
{
    return sprite[id];
}