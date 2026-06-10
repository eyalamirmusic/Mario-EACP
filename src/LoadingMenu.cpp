#include "LoadingMenu.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

void LoadingMenu::Update()
{
    if (SDL_GetTicks() >= time + 2500 + (loadingType ? 0 : 2750))
    {
        if (loadingType)
        {
            if (!CCore::getMap().getInEvent())
            {
                CCore::getMap().setSpawnPoint();
                CCore::getMap().loadLVL();
            }
            CCFG::getMM().setViewID(CCFG::getMM().eGame);
            CCFG::getMusic().changeMusic(true, true);
        }
        else
        {
            CCore::getMap().resetGameData();
            CCFG::getMM().setViewID(CCFG::getMM().eMainMenu);
        }
    }
    else
    {
        CCFG::getMusic().StopMusic();
    }
    CCore::getMap().UpdateBlocks();
}

void LoadingMenu::Draw(SDL_Renderer& renderer)
{
    if (loadingType)
    {
        CCore::getMap().DrawGameLayout(renderer);
        CCFG::getText().Draw(renderer, "WORLD", 320, 144);
        CCFG::getText().Draw(renderer, CCore::getMap().getLevelName(), 416, 144);

        CCore::getMap().getPlayer().getMarioSprite()->getTexture()->Draw(
            renderer, 342, 210 - CCore::getMap().getPlayer().getHitBoxY() / 2);

        CCFG::getText().Draw(renderer, "y", 384, 208);

        if (CCore::getMap().getPlayer().getNumOfLives() > 9)
        {
            CCore::getMap().getBlock(180)->getSprite()->getTexture()->Draw(
                renderer, 410, 210);
        }
        CCFG::getText().Draw(
            renderer,
            std::to_string(CCore::getMap().getPlayer().getNumOfLives()),
            432,
            208);
        CCFG::getText().DrawCenterX(renderer,
                                    "REMEMBER THAT YOU CAN RUN WITH "
                                        + CCFG::getKeyString(CCFG::keyIDShift),
                                    400,
                                    16);
    }
    else
    {
        CCore::getMap().DrawGameLayout(renderer);
        CCFG::getText().DrawCenterX(renderer, "GAME OVER", 240, 16);
    }
}

/* ******************************************** */

void LoadingMenu::updateTime()
{
    time = SDL_GetTicks();
}