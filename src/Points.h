#pragma once

#include "header.h"

class Points
{
public:
    Points(int iXPosToUse, int iYPosToUse, std::string sTextToUse);
    Points(int iXPosToUse,
           int iYPosToUse,
           std::string sTextToUse,
           int iWToUse,
           int iHToUse);
    ~Points();

    void Update();
    void Draw(SDL_Renderer* rR);

    bool getDelete();

private:
    int iXPos, iYPos, iYLEFT;

    std::string sText;

    int iW, iH;

    bool bDelete;
};
