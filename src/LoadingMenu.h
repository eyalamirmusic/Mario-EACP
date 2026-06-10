#pragma once

#include "Menu.h"

class LoadingMenu : public Menu
{
public:
    LoadingMenu();
    ~LoadingMenu();

    void Update();
    void Draw(SDL_Renderer* rR);

    void updateTime();

private:
    unsigned int iTime;

public:
    bool loadingType; // -- true = LOADING, false = GAME OVER
};
