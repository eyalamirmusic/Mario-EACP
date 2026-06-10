#pragma once

#include "Menu.h"

class PauseMenu final : public Menu
{
public:
    PauseMenu();

    void update() override;
    void draw(SDL_Renderer& renderer) override;

    void enter();
    void escape();

    void updateActiveButton(int dir) override;

private:
    SDL_Rect pause {220, 140, 360, 142};
};
