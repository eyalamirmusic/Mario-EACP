#include "MenuManager.h"
#include "Core.h"

MenuManager::MenuManager()
{
    mainMenu = new MainMenu();
    loadingMenu = new LoadingMenu();
    aboutMenu = new AboutMenu();
    optionsMenu = new OptionsMenu();
    pauseMenu = new PauseMenu();
}

void MenuManager::update()
{
    switch (currentGameState)
    {
        case gameState::eMainMenu:
            mainMenu->update();
            CCore::getMap().updateBlocks();
            break;
        case gameState::eGameLoading:
            loadingMenu->update();
            break;
        case gameState::eGame:
            CCore::getMap().update();
            CCore::getMap().updateMinionsCollisions();
            break;
        case gameState::eAbout:
            CCore::getMap().updateMinions();
            CCore::getMap().updateMinionBlocks();
            CCore::getMap().updateBlocks();
            aboutMenu->update();
            break;
        case gameState::eOptions:
            optionsMenu->update();
            break;
        case gameState::ePasue:
            pauseMenu->update();
            break;
    }
}

void MenuManager::draw(Renderer& renderer)
{
    switch (currentGameState)
    {
        case gameState::eMainMenu:
            CCore::getMap().drawMap(renderer);
            CCore::getMap().getPlayer().draw(renderer);
            CCore::getMap().drawGameLayout(renderer);
            mainMenu->draw(renderer);
            break;
        case gameState::eGameLoading:
            loadingMenu->draw(renderer);
            break;
        case gameState::eGame:
            CCore::getMap().draw(renderer);
            break;
        case gameState::eAbout:
            CCore::getMap().drawMap(renderer);
            CCore::getMap().drawMinions(renderer);
            aboutMenu->draw(renderer);
            break;
        case gameState::eOptions:
            CCore::getMap().drawMap(renderer);
            CCore::getMap().drawMinions(renderer);
            CCore::getMap().getPlayer().draw(renderer);
            CCore::getMap().drawGameLayout(renderer);
            optionsMenu->draw(renderer);
            break;
        case gameState::ePasue:
            CCore::getMap().drawMap(renderer);
            CCore::getMap().drawMinions(renderer);
            CCore::getMap().getPlayer().draw(renderer);
            CCore::getMap().drawGameLayout(renderer);
            pauseMenu->draw(renderer);
            break;
    }
}

Color MenuManager::getBackgroundColor()
{
    switch (currentGameState)
    {
        case gameState::eGameLoading:
            return Colors::Black;
        case gameState::eAbout:
            return aboutMenu->getBackgroundColor();
        default:
            return CCore::getMap().getBackgroundColor();
    }
}

void MenuManager::enter()
{
    switch (currentGameState)
    {
        case gameState::eMainMenu:
            mainMenu->enter();
            break;
        case gameState::eGame:
            CCore::getMap().setDrawLines(!CCore::getMap().getDrawLines());
            break;
        case gameState::eAbout:
            aboutMenu->enter();
            break;
        case gameState::eOptions:
            optionsMenu->enter();
            break;
        case gameState::ePasue:
            pauseMenu->enter();
            break;
        default:
            break;
    }
}

void MenuManager::escape()
{
    switch (currentGameState)
    {
        case gameState::eGame:

            break;
        case gameState::eAbout:
            aboutMenu->enter();
            break;
        case gameState::eOptions:
            optionsMenu->escape();
            break;
        case gameState::ePasue:
            pauseMenu->escape();
            break;
        case gameState::eMainMenu:
            mainMenu->escape();
            break;
        default:
            break;
    }
}

void MenuManager::setKey(uint16_t keyID)
{
    switch (currentGameState)
    {
        case gameState::eOptions:
            optionsMenu->setKey(keyID);
            break;
        default:
            break;
    }
}

void MenuManager::keyPressed(MenuDirection dir)
{
    switch (currentGameState)
    {
        case gameState::eMainMenu:
            mainMenu->updateActiveButton(dir);
            break;
        case gameState::eOptions:
            optionsMenu->updateActiveButton(dir);
            break;
        case gameState::ePasue:
            pauseMenu->updateActiveButton(dir);
            break;
        default:
            break;
    }
}

void MenuManager::resetActiveOptionID(gameState ID)
{
    switch (ID)
    {
        case gameState::eMainMenu:
            mainMenu->activeMenuOption = 0;
            break;
        case gameState::eOptions:
            optionsMenu->activeMenuOption = 0;
            break;
        case gameState::ePasue:
            pauseMenu->activeMenuOption = 0;
            break;
        default:
            break;
    }
}

MenuManager::gameState MenuManager::getViewID()
{
    return currentGameState;
}

void MenuManager::setViewID(gameState viewID)
{
    currentGameState = viewID;
}

CIMG* MenuManager::getActiveOption()
{
    return activeOption;
}

void MenuManager::setActiveOption(Renderer& renderer)
{
    activeOption = new CIMG("active_option", renderer);
}

LoadingMenu* MenuManager::getLoadingMenu()
{
    return loadingMenu;
}

AboutMenu* MenuManager::getAboutMenu()
{
    return aboutMenu;
}
OptionsMenu* MenuManager::getOptions()
{
    return optionsMenu;
}