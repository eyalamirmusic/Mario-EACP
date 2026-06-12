#pragma once

#include "Menu.h"

class MainMenu final : public Menu
{
public:
    MainMenu();

    void update() override;
    void draw(Renderer& renderer) override;

    void enter();
    void escape();

    void updateActiveButton(MenuDirection dir) override;

private:
    bool selectWorld = false;
    int activeWorldID = 0, activeSecondWorldID = 0;

    Rect selectWorldRect {122, 280, 306, 72};
};
