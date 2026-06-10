#pragma once

#include "Menu.h"

class PauseMenu : public Menu
{
public:
    PauseMenu();
    ~PauseMenu();

    void Update();
    void Draw(SDL_Renderer* rR);

    void enter();
    void escape();

    void updateActiveButton(int iDir);

private:
    SDL_Rect rPause;
};
