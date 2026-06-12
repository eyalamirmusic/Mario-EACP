#include "MainMenu.h"
#include "CFG.h"
#include "Core.h"

MainMenu::MainMenu()
{
    addOption("1 PLAYER GAME", 178, 276);
    addOption("OPTIONS", 222, 308);
    addOption("ABOUT", 237, 340);
}

void MainMenu::update()
{
    Game::getMusic().stopMusic();

    Menu::update();
}

void MainMenu::draw(Renderer& renderer)
{
    auto& state = Game::getGameState();
    auto& text = Game::getText();
    Game::getSMBLOGO().draw(renderer, 80, 48);
    Menu::draw(renderer);
    text.draw(
        renderer, "WWW.LUKASZJAKOWSKI.PL", 4, state.gameHeight - 4 - 8, 8, 0, 0, 0);
    text.draw(renderer,
              "WWW.LUKASZJAKOWSKI.PL",
              5,
              state.gameHeight - 5 - 8,
              8,
              255,
              255,
              255);

    if (selectWorld)
    {
        drawFramedRect(renderer, selectWorldRect, {4, 4, 4, 235});

        text.draw(renderer,
                  "SELECT WORLD",
                  selectWorldRect.x + selectWorldRect.w / 2
                      - text.getTextWidth("SELECT WORLD") / 2,
                  selectWorldRect.y + 16,
                  16,
                  255,
                  255,
                  255);

        for (int i = 0, extraX = 0; i < 8; i++)
        {
            if (i == activeWorldID)
            {
                Game::getText().draw(renderer,
                                     std::to_string(i + 1) + "-"
                                         + std::to_string(activeSecondWorldID + 1),
                                     selectWorldRect.x + 16 * (i + 1) + 16 * i
                                         + extraX,
                                     selectWorldRect.y + 16 + 24,
                                     16,
                                     255,
                                     255,
                                     255);

                extraX = 32;
            }
            else
            {
                Game::getText().draw(renderer,
                                     std::to_string(i + 1),
                                     selectWorldRect.x + 16 * (i + 1) + 16 * i
                                         + extraX,
                                     selectWorldRect.y + 16 + 24,
                                     16,
                                     90,
                                     90,
                                     90);
            }
        }
    }
}

void MainMenu::enter()
{
    auto& music = Game::getMusic();
    auto& menu = Game::getMM();
    switch (activeMenuOption)
    {
        case 0:
            if (!selectWorld)
            {
                selectWorld = true;
            }
            else
            {
                menu.getLoadingMenu()->updateTime();
                CCore::getMap().resetGameData();
                CCore::getMap().setCurrentLevelID(activeWorldID * 4
                                                  + activeSecondWorldID);
                menu.setViewID(menu.eGameLoading);
                menu.getLoadingMenu()->loadingType = true;
                CCore::getMap().setSpawnPointID(0);
                selectWorld = false;
            }
            break;
        case 1:
            menu.getOptions()->setEscapeToMainMenu(true);
            menu.resetActiveOptionID(menu.eOptions);
            menu.getOptions()->updateVolumeRect();
            menu.setViewID(menu.eOptions);
            break;
        case 2:
            menu.getAboutMenu()->updateTime();
            menu.setViewID(menu.eAbout);
            music.playMusic(music.mOVERWORLD);
            break;
    }
}

void MainMenu::escape()
{
    selectWorld = false;
}

void MainMenu::updateActiveButton(int dir)
{
    switch (dir)
    {
        case 0:
        case 2:
            if (!selectWorld)
            {
                Menu::updateActiveButton(dir);
            }
            else
            {
                switch (dir)
                {
                    case 0:
                        if (activeSecondWorldID < 1)
                        {
                            activeSecondWorldID = 3;
                        }
                        else
                        {
                            --activeSecondWorldID;
                        }
                        break;
                    case 2:
                        if (activeSecondWorldID > 2)
                        {
                            activeSecondWorldID = 0;
                        }
                        else
                        {
                            ++activeSecondWorldID;
                        }
                        break;
                }
            }
            break;
        case 1:
            if (selectWorld)
            {
                if (activeWorldID < 7)
                {
                    ++activeWorldID;
                }
                else
                {
                    activeWorldID = 0;
                }
            }
            break;
        case 3:
            if (selectWorld)
            {
                if (activeWorldID > 0)
                {
                    --activeWorldID;
                }
                else
                {
                    activeWorldID = 7;
                }
            }
            break;
    }
}