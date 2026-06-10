#pragma once

#define MENU_h

#include "header.h"
#include "MenuOption.h"
#include <ea_data_structures/Structures/OwnedVector.h>

class Menu
{
public:
    virtual ~Menu() = default;

    virtual void update();
    virtual void draw(SDL_Renderer& renderer);

    // ----- 0 = TOP, 1 = RIGHT, 2 = BOTTOM, 3 = LEFT
    virtual void updateActiveButton(int dir);

    EA::OwnedVector<MenuOption> mo;

    // ----- ID aktywnego buttona
    int activeMenuOption = 0;
    int numOfMenuOptions;
};
