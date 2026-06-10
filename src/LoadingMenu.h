#pragma once

#include "Menu.h"

class LoadingMenu final : public Menu
{
public:
    void update() override;
    void draw(SDL_Renderer& renderer) override;

    void updateTime();

private:
    unsigned int time = 0;

public:
    bool loadingType = true; // -- true = LOADING, false = GAME OVER
};
