#pragma once

#include "Menu.h"

class AboutMenu : public Menu
{
public:
    AboutMenu();
    ~AboutMenu();

    void Update();
    void Draw(SDL_Renderer* rR);

    void enter();

    void launch();
    void reset();

    void nextColor();
    int getColorStep(int iOld, int iNew);

    void setBackgroundColor(SDL_Renderer* rR);
    void updateTime();

private:
    unsigned int iTime;

    int cR, cG, cB, nR, nG, nB;
    int colorStepID, iColorID;

    // ----- true = RIGHT, false = LEFT
    bool moveDirection;

    int iNumOfUnits;
};
