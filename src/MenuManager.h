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

#include <cstdint>

class MenuManager
{
public:
    MenuManager();

    enum class gameState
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
    void draw(Renderer& renderer);

    Color getBackgroundColor();

    void enter();
    void escape();
    void setKey(uint16_t keyID);
    void keyPressed(MenuDirection dir);

    void resetActiveOptionID(gameState ID);

    gameState getViewID();
    void setViewID(gameState viewID);

    CIMG* getActiveOption();
    void setActiveOption(Renderer& renderer);

    LoadingMenu* getLoadingMenu();
    AboutMenu* getAboutMenu();

    OptionsMenu* getOptions();

private:
    EA::OwningPointer<CIMG> activeOption;

    EA::OwningPointer<MainMenu> mainMenu;
    EA::OwningPointer<LoadingMenu> loadingMenu;
    EA::OwningPointer<AboutMenu> aboutMenu;
    EA::OwningPointer<OptionsMenu> optionsMenu;
    EA::OwningPointer<PauseMenu> pauseMenu;

public:
    gameState currentGameState = gameState::eMainMenu;
};
