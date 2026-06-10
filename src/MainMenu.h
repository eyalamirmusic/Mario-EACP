#pragma once

#include "Menu.h"

class MainMenu final : public Menu
{
public:
    MainMenu();

    void update() override;
    void draw(SDL_Renderer& renderer) override;

    void enter();
    void escape();

    void updateActiveButton(int dir) override;

private:
    bool selectWorld = false;
    int activeWorldID = 0, activeSecondWorldID = 0;

    SDL_Rect selectWorldRect {122, 280, 306, 72};
};
