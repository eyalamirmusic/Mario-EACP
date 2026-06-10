#include "LoadingMenu.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

void LoadingMenu::update()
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
        CCFG::getMusic().stopMusic();
    }
    CCore::getMap().updateBlocks();
}

void LoadingMenu::draw(SDL_Renderer& renderer)
{
    if (loadingType)
    {
        CCore::getMap().drawGameLayout(renderer);
        CCFG::getText().draw(renderer, "WORLD", 320, 144);
        CCFG::getText().draw(renderer, CCore::getMap().getLevelName(), 416, 144);

        CCore::getMap().getPlayer().getMarioSprite()->getTexture()->draw(
            renderer, 342, 210 - CCore::getMap().getPlayer().getHitBoxY() / 2);

        CCFG::getText().draw(renderer, "y", 384, 208);

        if (CCore::getMap().getPlayer().getNumOfLives() > 9)
        {
            CCore::getMap().getBlock(180)->getSprite()->getTexture()->draw(
                renderer, 410, 210);
        }
        CCFG::getText().draw(
            renderer,
            std::to_string(CCore::getMap().getPlayer().getNumOfLives()),
            432,
            208);
        CCFG::getText().drawCenterX(renderer,
                                    "REMEMBER THAT YOU CAN RUN WITH "
                                        + CCFG::getKeyString(CCFG::keyIDShift),
                                    400,
                                    16);
    }
    else
    {
        CCore::getMap().drawGameLayout(renderer);
        CCFG::getText().drawCenterX(renderer, "GAME OVER", 240, 16);
    }
}

/* ******************************************** */

void LoadingMenu::updateTime()
{
    time = SDL_GetTicks();
}