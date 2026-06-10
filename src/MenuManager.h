#pragma once

#include "IMG.h"
#include "MainMenu.h"
#include "LoadingMenu.h"
#include "AboutMenu.h"
#include "Console.h"
#include "LevelEditor.h"
#include "OptionsMenu.h"
#include "PauseMenu.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

class MenuManager
{
public:
    MenuManager();

    enum gameState
    {
        eMainMenu,
        eGameLoading,
        eGame,
        eAbout,
        eOptions,
        ePasue,
        //eLevelEditor,
    };

    void update();
    void draw(SDL_Renderer& renderer);

    void setBackgroundColor(SDL_Renderer& renderer);

    void enter();
    void escape();
    void setKey(int keyID);
    void keyPressed(int dir);

    void resetActiveOptionID(gameState ID);

    int getViewID();
    void setViewID(gameState viewID);

    CIMG* getActiveOption();
    void setActiveOption(SDL_Renderer& renderer);

    LoadingMenu* getLoadingMenu();
    AboutMenu* getAboutMenu();

    //Console* getConsole();
    //LevelEditor* getLE();
    OptionsMenu* getOptions();

private:
    EA::OwningPointer<CIMG> activeOption;

    EA::OwningPointer<MainMenu> mainMenu;
    EA::OwningPointer<LoadingMenu> loadingMenu;
    EA::OwningPointer<AboutMenu> aboutMenu;
    EA::OwningPointer<OptionsMenu> optionsMenu;
    EA::OwningPointer<PauseMenu> pauseMenu;
    //EA::OwningPointer<Console> console;
    //EA::OwningPointer<LevelEditor> le;

public:
    gameState currentGameState = eMainMenu;
};
