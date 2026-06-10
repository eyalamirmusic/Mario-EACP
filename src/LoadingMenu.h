#pragma once

#include "Menu.h"

class LoadingMenu : public Menu
{
public:
    void Update();
    void Draw(SDL_Renderer& renderer);

    void updateTime();

private:
    unsigned int time = 0;

public:
    bool loadingType = true; // -- true = LOADING, false = GAME OVER
};
