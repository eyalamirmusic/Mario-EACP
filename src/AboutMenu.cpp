#include "AboutMenu.h"
#include "GameTime.h"
#include "CFG.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

AboutMenu::AboutMenu()
{
    addOption("MAIN MENU", 150, 340);

    srand((unsigned) ::time(NULL));
}

void AboutMenu::update()
{
    auto& state = Game::getGameState();
    if (GameTime::ticks() >= time + 35)
    {
        cR = getColorStep(cR, nR);
        cG = getColorStep(cG, nG);
        cB = getColorStep(cB, nB);

        if (colorStepID >= 15 || (cR == nR && cG == nG && cB == nB))
        {
            nextColor();
            colorStepID = 1;
        }
        else
        {
            ++colorStepID;
        }

        CCore::getMap().setLevelType(rand() % 4);

        if (rand() % 10 < 6)
        {
            CCore::getMap().addGoombas({-(int) CCore::getMap().getPos().x
                                            + rand() % (state.gameWidth + 128),
                                        -Grid::TileSize},
                                       rand() % 2 == 0);
            CCore::getMap().addGoombas({-(int) CCore::getMap().getPos().x
                                            + rand() % (state.gameWidth + 128),
                                        -Grid::TileSize},
                                       rand() % 2 == 0);
        }
        else if (rand() % 10 < 8)
        {
            CCore::getMap().addKoppa({-(int) CCore::getMap().getPos().x
                                          + rand() % (state.gameWidth + 128),
                                      -Grid::TileSize},
                                     0,
                                     rand() % 2 == 0);
            CCore::getMap().addKoppa({-(int) CCore::getMap().getPos().x
                                          + rand() % (state.gameWidth + 128),
                                      -Grid::TileSize},
                                     0,
                                     rand() % 2 == 0);
        }
        else if (rand() % 6 < 4)
        {
            CCore::getMap().addFire(
                {-CCore::getMap().getPos().x + (float)state.gameWidth + 128,
                 (float) state.gameHeight - 16.0f - (float) (rand() % 16 * Grid::TileSize)},
                state.gameHeight - Grid::HalfTile - rand() % 16 * Grid::TileSize);
        }
        else if (rand() % 6 < 4)
        {
            CCore::getMap().addBulletBill(
                {(int) (-CCore::getMap().getPos().x + (float)state.gameWidth + 128),
                 state.gameHeight - Grid::HalfTile - rand() % 16 * Grid::TileSize},
                true,
                1);
        }
        else
        {
            CCore::getMap().addFireBall({-(int) CCore::getMap().getPos().x
                                             + rand() % (state.gameWidth + 128) + 8,
                                         state.gameHeight - Grid::HalfTile - rand() % 16 * Grid::TileSize},
                                        rand() % 8 + 4 + 8,
                                        rand() % 360,
                                        rand() % 2 == 0);
        }

        time = GameTime::ticks();
    }

    if (moveDirection
        && (float)state.gameWidth - CCore::getMap().getPos().x
               >= (float)(CCore::getMap().getMapWidth() - 20) * Grid::TileSize)
    {
        moveDirection = !moveDirection;
    }
    else if (!moveDirection && -CCore::getMap().getPos().x <= 0)
    {
        moveDirection = !moveDirection;
    }

    CCore::getMap().setPos(
        {CCore::getMap().getPos().x + (float)(4 * (moveDirection ? -1 : 1)),
         CCore::getMap().getPos().y});
}

void AboutMenu::draw(Renderer& renderer)
{
    auto& text = Game::getText();
    text.drawWS(renderer, "MARIO V 1.03 - C++ AND SDL2", 150, 128, 0, 0, 0);
    text.drawWS(renderer, "AUTOR: LUKASZ JAKOWSKI", 150, 146, 0, 0, 0);

    text.drawWS(renderer, "INFORMATYKA INZ 2012-2016", 150, 188, 0, 0, 0);
    text.drawWS(renderer, "UNIWERSYTET SLASKI W KATOWICACH", 150, 206, 0, 0, 0);
    text.drawWS(renderer, "MAJ 2014", 150, 224, 0, 0, 0);

    text.drawWS(renderer, "WWW.LUKASZJAKOWSKI.PL", 150, 264, 0, 0, 0);

    for (int i = 0; i < mo.size(); i++)
    {
        Game::getText().drawWS(renderer,
                               mo[i]->getText(),
                               mo[i]->getPos().x,
                               mo[i]->getPos().y,
                               0,
                               0,
                               0);
    }

    Game::getMM().getActiveOption()->draw(renderer,
                                          mo[activeMenuOption]->getPos().x - Grid::TileSize,
                                          mo[activeMenuOption]->getPos().y);
}

void AboutMenu::enter()
{
    auto& menu = Game::getMM();
    menu.resetActiveOptionID(MenuManager::gameState::eMainMenu);
    menu.setViewID(MenuManager::gameState::eMainMenu);
    reset();
    Game::getMusic().stopMusic();
}

void AboutMenu::launch()
{
    cR = 93;
    cG = 148;
    cB = 252;
}

void AboutMenu::reset()
{
    CCore::getMap().setPos({0, CCore::getMap().getPos().y});
    CCore::getMap().loadLVL();
}

void AboutMenu::nextColor()
{
    int n = colorID;

    while (n == colorID)
    {
        colorID = rand() % 16;
    }

    ++colorID;

    switch (colorID)
    {
        case 0:
            nR = 73;
            nG = 133;
            nB = 203;
            break;
        case 1:
            nR = 197;
            nG = 197;
            nB = 223;
            break;
        case 2:
            nR = 27;
            nG = 60;
            nB = 173;
            break;
        case 3:
            nR = 6;
            nG = 21;
            nB = 86;
            break;
        case 4:
            nR = 183;
            nG = 85;
            nB = 76;
            break;
        case 5:
            nR = 110;
            nG = 58;
            nB = 70;
            break;
        case 6:
            nR = 55;
            nG = 19;
            nB = 63;
            break;
        case 7:
            nR = 115;
            nG = 53;
            nB = 126;
            break;
        case 8:
            nR = 227;
            nG = 200;
            nB = 0;
            break;
        case 9:
            nR = 255;
            nG = 180;
            nB = 2;
            break;
        case 10:
            nR = 231;
            nG = 51;
            nB = 24;
            break;
        case 11:
            nR = 255;
            nG = 180;
            nB = 2;
            break;
        case 12:
            nR = 4;
            nG = 2;
            nB = 15;
            break;
        case 13:
            nR = 135;
            nG = 178;
            nB = 168;
            break;
        case 14:
            nR = 64;
            nG = 43;
            nB = 24;
            break;
        case 15:
            nR = rand() % 255;
            nG = rand() % 255;
            nB = rand() % 255;
            break;
    }
}

int AboutMenu::getColorStep(int oldValue, int newValue)
{
    return oldValue
           + (oldValue > newValue ? (newValue - oldValue) * colorStepID / 30
                                  : (newValue - oldValue) * colorStepID / 30);
}

Color AboutMenu::getBackgroundColor()
{
    return {cR, cG, cB, 255};
}

void AboutMenu::updateTime()
{
    time = GameTime::ticks();
}