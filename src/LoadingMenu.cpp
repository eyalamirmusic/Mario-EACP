#include "LoadingMenu.h"
#include "GameTime.h"
#include "CFG.h"
#include "Core.h"

void LoadingMenu::update()
{
    auto& music = Game::getMusic();
    auto& menu = Game::getMM();
    if (GameTime::ticks() >= time + 2500 + (loadingType ? 0 : 2750))
    {
        if (loadingType)
        {
            if (!CCore::getMap().getInEvent())
            {
                CCore::getMap().setSpawnPoint();
                CCore::getMap().loadLVL();
            }
            menu.setViewID(MenuManager::gameState::eGame);
            music.changeMusic(true, true);
        }
        else
        {
            CCore::getMap().resetGameData();
            menu.setViewID(MenuManager::gameState::eMainMenu);
        }
    }
    else
    {
        music.stopMusic();
    }
    CCore::getMap().updateBlocks();
}

void LoadingMenu::draw(Renderer& renderer)
{
    auto& text = Game::getText();
    if (loadingType)
    {
        CCore::getMap().drawGameLayout(renderer);
        text.draw(renderer, "WORLD", 320, 144);
        text.draw(renderer, CCore::getMap().getLevelName(), 416, 144);

        CCore::getMap().getPlayer().getMarioSprite()->getTexture()->draw(
            renderer, 342, 210 - CCore::getMap().getPlayer().getHitBoxY() / 2);

        text.draw(renderer, "y", 384, 208);

        if (CCore::getMap().getPlayer().getNumOfLives() > 9)
        {
            CCore::getMap().getBlock(180)->getSprite()->getTexture()->draw(
                renderer, 410, 210);
        }
        text.draw(renderer,
                  std::to_string(CCore::getMap().getPlayer().getNumOfLives()),
                  432,
                  208);
        text.drawCenterX(renderer,
                         "REMEMBER THAT YOU CAN RUN WITH "
                             + Game::getKeyString(Game::getGameState().keyIDShift),
                         400,
                         16);
    }
    else
    {
        CCore::getMap().drawGameLayout(renderer);
        text.drawCenterX(renderer, "GAME OVER", 240, 16);
    }
}

void LoadingMenu::updateTime()
{
    time = GameTime::ticks();
}