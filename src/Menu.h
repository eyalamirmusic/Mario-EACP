#pragma once

#define MENU_h

#include "Geometry.h"
#include "header.h"
#include "MenuOption.h"
#include <ea_data_structures/Structures/OwnedVector.h>

// ----- Direction the player pressed to move the menu selection
enum class MenuDirection
{
    Up = 0,
    Right = 1,
    Down = 2,
    Left = 3,
};

class Menu
{
public:
    virtual ~Menu() = default;

    virtual void update();
    virtual void draw(Renderer& renderer);

    virtual void updateActiveButton(MenuDirection dir);

protected:
    void addOption(std::string text, int x, int y);

    // ----- Fills the rect and draws a white border inset by one pixel
    void drawFramedRect(Renderer& renderer, Rect rect, Color fillColor);

    // ----- Draws all options, highlighting the active one
    void drawHighlightedOptions(Renderer& renderer, bool centerX);

public:
    EA::OwnedVector<MenuOption> mo;

    // ----- ID aktywnego buttona
    int activeMenuOption = 0;
    int numOfMenuOptions;
};
