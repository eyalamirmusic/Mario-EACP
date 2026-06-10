#include "Menu.h"
#include "CFG.h"

/* ******************************************** */

void Menu::Update() {}

void Menu::Draw(SDL_Renderer& renderer)
{
    for (int i = 0; i < mo.size(); i++)
    {
        CCFG::getText().Draw(
            renderer, mo[i]->getText(), mo[i]->getXPos(), mo[i]->getYPos());
    }

    CCFG::getMM().getActiveOption()->Draw(renderer,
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