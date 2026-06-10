#include "PauseMenu.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

PauseMenu::PauseMenu()
{
    mo.createNew("RESUME", 0, 156);
    mo.createNew("OPTIONS", 0, 180);

    mo.createNew("QUIT TO MENU", 0, 228);
    mo.createNew("QUIT TO DESKTOP", 0, 252);

    numOfMenuOptions = mo.size();
}

/* ******************************************** */

void PauseMenu::update() {}

void PauseMenu::draw(SDL_Renderer& renderer)
{
    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(&renderer, 4, 4, 4, 235);
    SDL_RenderFillRect(&renderer, &pause);
    SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
    pause.x += 1;
    pause.y += 1;
    pause.h -= 2;
    pause.w -= 2;
    SDL_RenderDrawRect(&renderer, &pause);
    pause.x -= 1;
    pause.y -= 1;
    pause.h += 2;
    pause.w += 2;

    for (int i = 0; i < mo.size(); i++)
    {
        if (i == activeMenuOption)
        {
            CCFG::getText().drawCenterX(
                renderer, mo[i]->getText(), mo[i]->getYPos(), 16, 255, 255, 255);
        }
        else
        {
            CCFG::getText().drawCenterX(
                renderer, mo[i]->getText(), mo[i]->getYPos(), 16, 90, 90, 90);
        }
    }

    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_NONE);
    CCore::getMap().setBackgroundColor(renderer);
}

/* ******************************************** */

void PauseMenu::enter()
{
    switch (activeMenuOption)
    {
        case 0:
            CCFG::getMM().setViewID(CCFG::getMM().eGame);
            CCFG::getMusic().playMusic();
            break;
        case 1:
            CCFG::getMM().getOptions()->setEscapeToMainMenu(false);
            CCFG::getMM().resetActiveOptionID(CCFG::getMM().eOptions);
            CCFG::getMM().getOptions()->updateVolumeRect();
            CCFG::getMM().setViewID(CCFG::getMM().eOptions);
            break;
        case 2:
            CCore::getMap().resetGameData();
            CCFG::getMM().setViewID(CCFG::getMM().eMainMenu);
            break;
        case 3:
            CCore::quitGame = true;
            break;
    }
}

void PauseMenu::escape()
{
    CCFG::getMM().setViewID(CCFG::getMM().eGame);
    CCFG::getMusic().pauseMusic();
}

void PauseMenu::updateActiveButton(int dir)
{
    Menu::updateActiveButton(dir);
}