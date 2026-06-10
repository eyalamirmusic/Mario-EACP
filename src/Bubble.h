#pragma once

#include "header.h"
#include "IMG.h"

class Bubble
{
public:
    Bubble(int iXPosToUse, int iYPosToUse);
    ~Bubble();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    int getBlockID();
    bool getDestroy();

private:
    int iXPos, iYPos;

    bool bDestoy; // -- DELETE BUBBLE
    int iBlockID;
};
