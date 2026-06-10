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

void Menu::addOption(std::string text, int x, int y)
{
    mo.createNew(std::move(text), x, y);
    numOfMenuOptions = mo.size();
}

void Menu::drawFramedRect(SDL_Renderer& renderer, SDL_Rect rect, SDL_Color fillColor)
{
    SDL_SetRenderDrawColor(
        &renderer, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    SDL_RenderFillRect(&renderer, &rect);
    SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
    rect.x += 1;
    rect.y += 1;
    rect.h -= 2;
    rect.w -= 2;
    SDL_RenderDrawRect(&renderer, &rect);
}

void Menu::drawHighlightedOptions(SDL_Renderer& renderer, bool centerX)
{
    for (int i = 0; i < mo.size(); i++)
    {
        const int color = i == activeMenuOption ? 255 : 90;

        if (centerX)
        {
            CCFG::getText().drawCenterX(renderer,
                                        mo[i]->getText(),
                                        mo[i]->getYPos(),
                                        16,
                                        color,
                                        color,
                                        color);
        }
        else
        {
            CCFG::getText().draw(renderer,
                                 mo[i]->getText(),
                                 mo[i]->getXPos(),
                                 mo[i]->getYPos(),
                                 16,
                                 color,
                                 color,
                                 color);
        }
    }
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