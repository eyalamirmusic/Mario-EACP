#pragma once

#include "Menu.h"

class PauseMenu : public Menu
{
public:
    PauseMenu();

    void Update();
    void Draw(SDL_Renderer& renderer);

    void enter();
    void escape();

    void updateActiveButton(int dir);

private:
    SDL_Rect pause {220, 140, 360, 142};
};
