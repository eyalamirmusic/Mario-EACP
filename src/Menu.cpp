#include "Menu.h"
#include "CFG.h"

/* ******************************************** */

void Menu::update() {}

void Menu::draw(SDL_Renderer& renderer)
{
    for (int i = 0; i < mo.size(); i++)
    {
        CCFG::getText().draw(
            renderer, mo[i]->getText(), mo[i]->getXPos(), mo[i]->getYPos());
    }

    CCFG::getMM().getActiveOption()->draw(renderer,
                                          mo[activeMenuOption]->getXPos() - 32,
                                          mo[activeMenuOption]->getYPos());
}

/* ******************************************** */

void Menu::updateActiveButton(int dir)
{
    switch (dir)
    {
        case 0:
            if (activeMenuOption - 1 < 0)
            {
                activeMenuOption = numOfMenuOptions - 1;
            }
            else
            {
                --activeMenuOption;
            }
            break;
        case 2:
            if (activeMenuOption + 1 >= numOfMenuOptions)
            {
                activeMenuOption = 0;
            }
            else
            {
                ++activeMenuOption;
            }
            break;
        default:
            break;
    }
}