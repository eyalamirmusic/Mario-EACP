#include "Sprite.h"

/* ******************************************** */

Sprite::Sprite() {}

Sprite::Sprite(SDL_Renderer& renderer,
               std::vector<std::string> spriteNames,
               std::vector<unsigned int> delayToUse,
               bool rotateToUse)
{
    delay = delayToUse;
    rotate = rotateToUse;

    endFrame = spriteNames.size() - 1;

    for (int i = 0; i < endFrame + 1; i++)
    {
        sprite.createNew(spriteNames[i], renderer);
    }
}

/* ******************************************** */

void Sprite::Update()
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