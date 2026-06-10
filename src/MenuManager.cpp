#include "MenuManager.h"
#include "Core.h"

/* ******************************************** */

MenuManager::MenuManager()
{
    mainMenu = new MainMenu();
    loadingMenu = new LoadingMenu();
    aboutMenu = new AboutMenu();
    //console = new Console();
    optionsMenu = new OptionsMenu();
    //le = new LevelEditor();
    pauseMenu = new PauseMenu();
}

/* ******************************************** */

void MenuManager::Update()
{
    switch (currentGameState)
    {
        case eMainMenu:
            mainMenu->Update();
            CCore::getMap().UpdateBlocks();
            break;
        case eGameLoading:
            loadingMenu->Update();
            break;
        case eGame:
            CCore::getMap().Update();
            CCore::getMap().UpdateMinionsCollisions();
            //le->Update();
            break;
        case eAbout:
            CCore::getMap().UpdateMinions();
            CCore::getMap().UpdateMinionBlokcs();
            CCore::getMap().UpdateBlocks();
            aboutMenu->Update();
            break;
        case eOptions:
            optionsMenu->Update();
            break;
        case ePasue:
            pauseMenu->Update();
            break;
    }
}

void MenuManager::Draw(SDL_Renderer& renderer)
{
    switch (currentGameState)
    {
        case eMainMenu:
            CCore::getMap().DrawMap(renderer);
            CCore::getMap().getPlayer().Draw(renderer);
            CCore::getMap().DrawGameLayout(renderer);
            mainMenu->Draw(renderer);
            break;
        case eGameLoading:
            loadingMenu->Draw(renderer);
            break;
        case eGame:
            CCore::getMap().Draw(renderer);
            //le->Draw(renderer);
            break;
        case eAbout:
            CCore::getMap().DrawMap(renderer);
            //CCore::getMap().getPlayer().Draw(renderer);
            CCore::getMap().DrawMinions(renderer);
            aboutMenu->Draw(renderer);
            break;
        case eOptions:
            CCore::getMap().DrawMap(renderer);
            CCore::getMap().DrawMinions(renderer);
            CCore::getMap().getPlayer().Draw(renderer);
            CCore::getMap().DrawGameLayout(renderer);
            optionsMenu->Draw(renderer);
            break;
        case ePasue:
            CCore::getMap().DrawMap(renderer);
            CCore::getMap().DrawMinions(renderer);
            CCore::getMap().getPlayer().Draw(renderer);
            CCore::getMap().DrawGameLayout(renderer);
            pauseMenu->Draw(renderer);
            break;
    }
    /* -- CRT EFFECT
	SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(&renderer, 0, 0, 0, CCFG::getMusic().getVolume());
	for(int i = 0; i < CCFG::GAME_WIDTH; i += 2) {
		SDL_RenderDrawLine(&renderer, i, 0, i, CCFG::GAME_WIDTH);
	}
	for(int i = 0; i < CCFG::GAME_HEIGHT; i += 2) {
		SDL_RenderDrawLine(&renderer, 0, i, CCFG::GAME_WIDTH, i);
	}*/

    //console->Draw(renderer);
}

void MenuManager::setBackgroundColor(SDL_Renderer& renderer)
{
    switch (currentGameState)
    {
        case eMainMenu:
            CCore::getMap().setBackgroundColor(renderer);
            break;
        case eGameLoading:
            SDL_SetRenderDrawColor(&renderer, 0, 0, 0, 255);
            break;
        case eGame:
            CCore::getMap().setBackgroundColor(renderer);
            break;
        case eAbout:
            aboutMenu->setBackgroundColor(renderer);
            break;
        default:
            break;
    }
}

/* ******************************************** */

void MenuManager::enter()
{
    switch (currentGameState)
    {
        case eMainMenu:
            mainMenu->enter();
            break;
        case eGame:
            CCore::getMap().setDrawLines(!CCore::getMap().getDrawLines());
            break;
        case eAbout:
            aboutMenu->enter();
            break;
        case eOptions:
            optionsMenu->enter();
            break;
        case ePasue:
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
        case eGame:

            break;
        case eAbout:
            aboutMenu->enter();
            break;
        case eOptions:
            optionsMenu->escape();
            break;
        case ePasue:
            pauseMenu->escape();
            break;
        case eMainMenu:
            mainMenu->escape();
            break;
        default:
            break;
    }
}

void MenuManager::setKey(int keyID)
{
    switch (currentGameState)
    {
        case eOptions:
            optionsMenu->setKey(keyID);
            break;
        default:
            break;
    }
}

void MenuManager::keyPressed(int dir)
{
    switch (currentGameState)
    {
        case eMainMenu:
            mainMenu->updateActiveButton(dir);
            break;
        case eOptions:
            optionsMenu->updateActiveButton(dir);
            break;
        case ePasue:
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
        case eMainMenu:
            mainMenu->activeMenuOption = 0;
            break;
        case eOptions:
            optionsMenu->activeMenuOption = 0;
            break;
        case ePasue:
            pauseMenu->activeMenuOption = 0;
            break;
        default:
            break;
    }
}

/* ******************************************** */

int MenuManager::getViewID()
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

void MenuManager::setActiveOption(SDL_Renderer& renderer)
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
/*
Console* MenuManager::getConsole() {
	return console;
}

LevelEditor* MenuManager::getLE() {
	return le;
}
*/
OptionsMenu* MenuManager::getOptions()
{
    return optionsMenu;
}