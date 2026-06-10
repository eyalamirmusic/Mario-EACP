#include "Sprite.h"
#include "GameTime.h"

Sprite::Sprite() {}

Sprite::Sprite(Renderer& renderer,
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

void Sprite::update()
{
    if (GameTime::ticks() - delay[currentFrame] > timePassed)
    {
        timePassed = GameTime::ticks();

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

CIMG* Sprite::getTexture()
{
    return sprite[currentFrame];
}

CIMG* Sprite::getTexture(int id)
{
    return sprite[id];
}