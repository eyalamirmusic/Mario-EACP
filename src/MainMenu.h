#pragma once

#include "Menu.h"

class MainMenu : public Menu
{
public:
    MainMenu();

    void Update();
    void Draw(SDL_Renderer& renderer);

    void enter();
    void escape();

    void updateActiveButton(int dir);

private:
    bool selectWorld = false;
    int activeWorldID = 0, activeSecondWorldID = 0;

    SDL_Rect selectWorldRect {122, 280, 306, 72};
};
