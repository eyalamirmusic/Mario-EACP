#include "PauseMenu.h"
#include "CFG.h"
#include "Core.h"

PauseMenu::PauseMenu()
{
    addOption("RESUME", 0, 156);
    addOption("OPTIONS", 0, 180);

    addOption("QUIT TO MENU", 0, 228);
    addOption("QUIT TO DESKTOP", 0, 252);
}

void PauseMenu::draw(Renderer& renderer)
{
    drawFramedRect(renderer, pause, {4, 4, 4, 235});

    drawHighlightedOptions(renderer, true);
}

void PauseMenu::enter()
{
    auto& menu = Game::getMM();
    switch (activeMenuOption)
    {
        case 0:
            menu.setViewID(MenuManager::gameState::eGame);
            Game::getMusic().playMusic();
            break;
        case 1:
            menu.getOptions()->setEscapeToMainMenu(false);
            menu.resetActiveOptionID(MenuManager::gameState::eOptions);
            menu.getOptions()->updateVolumeRect();
            menu.setViewID(MenuManager::gameState::eOptions);
            break;
        case 2:
            CCore::getMap().resetGameData();
            menu.setViewID(MenuManager::gameState::eMainMenu);
            break;
        case 3:
            CCore::quitGame = true;
            break;
    }
}

void PauseMenu::escape()
{
    auto& menu = Game::getMM();
    menu.setViewID(MenuManager::gameState::eGame);
    Game::getMusic().pauseMusic();
}