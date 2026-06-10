#pragma once

#include "header.h"
#include "Vector2.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

class BlockDebris
{
public:
    BlockDebris(int xPos, int yPos);

    void Update();
    void Draw(SDL_Renderer& renderer);

    int getDebrisState();

private:
    // ----- 0 = Animation, -1 = Delete
    int debrisState = 0;

    EA::OwningPointer<Vector2> positionL;
    EA::OwningPointer<Vector2> positionR;
    EA::OwningPointer<Vector2> positionL2;
    EA::OwningPointer<Vector2> positionR2;

    int frameID;

    float speedX = 2.15f, speedY = 1;

    bool rotate = false;
};
