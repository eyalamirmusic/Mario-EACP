#pragma once

#include "Menu.h"

class AboutMenu final : public Menu
{
public:
    AboutMenu();

    void update() override;
    void draw(SDL_Renderer& renderer) override;

    void enter();

    void launch();
    void reset();

    void nextColor();
    int getColorStep(int oldValue, int newValue);

    void setBackgroundColor(SDL_Renderer& renderer);
    void updateTime();

private:
    unsigned int time;

    int cR = 93, cG = 148, cB = 252, nR = 0, nG = 0, nB = 0;
    int colorStepID = 1, colorID = 0;

    // ----- true = RIGHT, false = LEFT
    bool moveDirection = true;
};
