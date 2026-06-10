#include "PauseMenu.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

PauseMenu::PauseMenu()
{
    addOption("RESUME", 0, 156);
    addOption("OPTIONS", 0, 180);

    addOption("QUIT TO MENU", 0, 228);
    addOption("QUIT TO DESKTOP", 0, 252);
}

/* ******************************************** */

void PauseMenu::update() {}

void PauseMenu::draw(SDL_Renderer& renderer)
{
    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
    drawFramedRect(renderer, pause, {4, 4, 4, 235});

    drawHighlightedOptions(renderer, true);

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