#pragma once

#include "Menu.h"

class OptionsMenu final : public Menu
{
public:
    OptionsMenu();

    void update() override;
    void draw(SDL_Renderer& renderer) override;

    void enter();
    void escape();
    void setKey(int keyID);

    void updateActiveButton(int dir) override;

    void updateVolumeRect();

    void setEscapeToMainMenu(bool escapeToMainMenuToUse);

private:
    SDL_Rect rect {58, 48, 403, 324};
    SDL_Rect setKeyRect {75, 284, 369, 71};
    SDL_Rect volumeBG {185, 65, 200, 16};
    SDL_Rect volume {185, 65, 100, 16};

    bool inSetKey = false, resetSetKey = false;

    bool escapeToMainMenu = true;
};
