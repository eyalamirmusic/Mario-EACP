#pragma once

#include "Menu.h"

#include <cstdint>

class OptionsMenu final : public Menu
{
public:
    OptionsMenu();

    void update() override;
    void draw(Renderer& renderer) override;

    void enter();
    void escape();
    void setKey(uint16_t keyID);

    void updateActiveButton(MenuDirection dir) override;

    void updateVolumeRect();

    void setEscapeToMainMenu(bool escapeToMainMenuToUse);

private:
    Rect rect {58, 48, 403, 324};
    Rect setKeyRect {75, 284, 369, 71};
    Rect volumeBG {185, 65, 200, 16};
    Rect volume {185, 65, 100, 16};

    bool inSetKey = false, resetSetKey = false;

    bool escapeToMainMenu = true;
};
