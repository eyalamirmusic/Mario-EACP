#include "MainMenu.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

MainMenu::MainMenu()
{
    mo.createNew("1 PLAYER GAME", 178, 276);
    mo.createNew("OPTIONS", 222, 308);
    mo.createNew("ABOUT", 237, 340);

    numOfMenuOptions = mo.size();
}

/* ******************************************** */

void MainMenu::Update()
{
    CCFG::getMusic().StopMusic();

    Menu::Update();
}

void MainMenu::Draw(SDL_Renderer& renderer)
{
    CCFG::getSMBLOGO().Draw(renderer, 80, 48);
    Menu::Draw(renderer);
    CCFG::getText().Draw(
        renderer, "WWW.LUKASZJAKOWSKI.PL", 4, CCFG::GAME_HEIGHT - 4 - 8, 8, 0, 0, 0);
    CCFG::getText().Draw(renderer,
                         "WWW.LUKASZJAKOWSKI.PL",
                         5,
                         CCFG::GAME_HEIGHT - 5 - 8,
                         8,
                         255,
                         255,
                         255);

    if (selectWorld)
    {
        SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(&renderer, 4, 4, 4, 235);
        SDL_RenderFillRect(&renderer, &selectWorldRect);
        SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
        selectWorldRect.x += 1;
        selectWorldRect.y += 1;
        selectWorldRect.h -= 2;
        selectWorldRect.w -= 2;
        SDL_RenderDrawRect(&renderer, &selectWorldRect);
        selectWorldRect.x -= 1;
        selectWorldRect.y -= 1;
        selectWorldRect.h += 2;
        selectWorldRect.w += 2;

        CCFG::getText().Draw(renderer,
                             "SELECT WORLD",
                             selectWorldRect.x + selectWorldRect.w / 2
                                 - CCFG::getText().getTextWidth("SELECT WORLD") / 2,
                             selectWorldRect.y + 16,
                             16,
                             255,
                             255,
                             255);

        for (int i = 0, extraX = 0; i < 8; i++)
        {
            if (i == activeWorldID)
            {
                CCFG::getText().Draw(renderer,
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

                /*for(int j = 0; j < 4; j++) {
					if(j == activeSecondWorldID) {
						CCFG::getText().Draw(renderer, std::to_string(j + 1), selectWorldRect.x + 16*(i + 1) + 16*i, selectWorldRect.y + 40 + 24*j, 16, 255, 255, 255);
					} else {
						CCFG::getText().Draw(renderer, std::to_string(j + 1), selectWorldRect.x + 16*(i + 1) + 16*i, selectWorldRect.y + 40 + 24*j, 16, 90, 90, 90);
					}
				}*/
            }
            else
            {
                CCFG::getText().Draw(renderer,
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

        SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_NONE);
        CCore::getMap().setBackgroundColor(renderer);
    }
}

/* ******************************************** */

void MainMenu::enter()
{
    switch (activeMenuOption)
    {
        case 0:
            if (!selectWorld)
            {
                selectWorld = true;
            }
            else
            {
                CCFG::getMM().getLoadingMenu()->updateTime();
                CCore::getMap().resetGameData();
                CCore::getMap().setCurrentLevelID(activeWorldID * 4
                                                  + activeSecondWorldID);
                CCFG::getMM().setViewID(CCFG::getMM().eGameLoading);
                CCFG::getMM().getLoadingMenu()->loadingType = true;
                CCore::getMap().setSpawnPointID(0);
                selectWorld = false;
            }
            break;
        case 1:
            CCFG::getMM().getOptions()->setEscapeToMainMenu(true);
            CCFG::getMM().resetActiveOptionID(CCFG::getMM().eOptions);
            CCFG::getMM().getOptions()->updateVolumeRect();
            CCFG::getMM().setViewID(CCFG::getMM().eOptions);
            break;
        case 2:
            CCFG::getMM().getAboutMenu()->updateTime();
            CCFG::getMM().setViewID(CCFG::getMM().eAbout);
            CCFG::getMusic().PlayMusic(CCFG::getMusic().mOVERWORLD);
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