#pragma once

#define MENU_h

#include "Geometry.h"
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

protected:
    void addOption(std::string text, int x, int y);

    // ----- Fills the rect and draws a white border inset by one pixel
    void drawFramedRect(SDL_Renderer& renderer, Rect rect, Color fillColor);

    // ----- Draws all options, highlighting the active one
    void drawHighlightedOptions(SDL_Renderer& renderer, bool centerX);

public:
    EA::OwnedVector<MenuOption> mo;

    // ----- ID aktywnego buttona
    int activeMenuOption = 0;
    int numOfMenuOptions;
};
