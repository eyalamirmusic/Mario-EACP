#pragma once

#include "Menu.h"

class PauseMenu final : public Menu
{
public:
    PauseMenu();

    void draw(Renderer& renderer) override;

    void enter();
    void escape();

private:
    Rect pause {220, 140, 360, 142};
};
