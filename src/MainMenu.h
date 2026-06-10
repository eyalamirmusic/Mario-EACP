#pragma once

#include "Menu.h"

class MainMenu : public Menu
{
public:
    MainMenu();
    ~MainMenu();

    void Update();
    void Draw(SDL_Renderer* rR);

    void enter();
    void escape();

    void updateActiveButton(int iDir);

private:
    bool selectWorld;
    int activeWorldID, activeSecondWorldID;

    SDL_Rect rSelectWorld;
};
