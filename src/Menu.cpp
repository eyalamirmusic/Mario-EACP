#include "Menu.h"
#include "CFG.h"
#include "Renderer.h"

void Menu::update() {}

void Menu::draw(Renderer& renderer)
{
    for (int i = 0; i < mo.size(); i++)
    {
        Game::getText().draw(
            renderer, mo[i]->getText(), mo[i]->getXPos(), mo[i]->getYPos());
    }

    Game::getMM().getActiveOption()->draw(renderer,
                                          mo[activeMenuOption]->getXPos() - 32,
                                          mo[activeMenuOption]->getYPos());
}

void Menu::addOption(std::string text, int x, int y)
{
    mo.createNew(std::move(text), x, y);
    numOfMenuOptions = mo.size();
}

void Menu::drawFramedRect(Renderer& renderer, Rect rect, Color fillColor)
{
    renderer.fillRect(rect, fillColor);
    rect.x += 1;
    rect.y += 1;
    rect.h -= 2;
    rect.w -= 2;
    renderer.drawRect(rect, {255, 255, 255, 255});
}

void Menu::drawHighlightedOptions(Renderer& renderer, bool centerX)
{
    for (int i = 0; i < mo.size(); i++)
    {
        const int color = i == activeMenuOption ? 255 : 90;

        if (centerX)
        {
            Game::getText().drawCenterX(renderer,
                                        mo[i]->getText(),
                                        mo[i]->getYPos(),
                                        16,
                                        color,
                                        color,
                                        color);
        }
        else
        {
            Game::getText().draw(renderer,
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