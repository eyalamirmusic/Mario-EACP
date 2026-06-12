#include "Event.h"
#include "GameTime.h"
#include "Core.h"
#include "Grid.h"

void Event::draw(Renderer& renderer)
{
    for (int i = 0; i < reDrawX.size(); i++)
    {
        if (reDrawX[i] < CCore::getMap().getMapWidth())
            CCore::getMap()
                .getBlock(CCore::getMap()
                              .getMapBlock(reDrawX[i], reDrawY[i])
                              ->getBlockID())
                ->draw(renderer,
                       Grid::TileSize * reDrawX[i] + (int) CCore::getMap().getPos().x,
                       Game::getGameState().gameHeight - Grid::TileSize * reDrawY[i] - Grid::HalfTile);
    }
}

void Event::animation()
{
    switch (eventTypeID)
    {
        case eventType::eNormal:
        {
            normal();
            break;
        }
        case eventType::eEnd:
        {
            normal();
            end();
            break;
        }
        case eventType::eBossEnd:
        {
            normal();
            break;
        }
        default:
            normal();
            break;
    }
}

void Event::normal()
{
    auto& gameState = Game::getGameState();
    auto& music = Game::getMusic();
    auto& menu = Game::getMM();
    if (state)
    {
        if (oldDir.size() > stepID)
        {
            if (oldLength[stepID] > 0)
            {
                switch (oldDir[stepID])
                {
                    case animationType::eTOP: // TOP
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        oldLength[stepID] -= speed;
                        break;
                    case animationType::eBOT:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 + (float) speed});
                        oldLength[stepID] -= speed;
                        break;
                    case animationType::eRIGHT:
                        CCore::getMap().getPlayer().setPos(
                            {(float) CCore::getMap().getPlayer().getPos().x + (float) speed,
                             CCore::getMap().getPlayer().getPos().y});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().moveAnimation();
                        CCore::getMap().getPlayer().setMoveDirection(true);
                        break;
                    case animationType::eRIGHTEND:
                        CCore::getMap().setPos(
                            {(float) CCore::getMap().getPos().x - (float) speed,
                             CCore::getMap().getPos().y});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().moveAnimation();
                        CCore::getMap().getPlayer().setMoveDirection(true);
                        break;
                    case animationType::eLEFT:
                        CCore::getMap().getPlayer().setPos(
                            {(float) CCore::getMap().getPlayer().getPos().x - (float) speed,
                             CCore::getMap().getPlayer().getPos().y});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().moveAnimation();
                        CCore::getMap().getPlayer().setMoveDirection(false);
                        break;
                    case animationType::eBOTRIGHTEND: // BOT & RIGHT
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 + (float) speed});
                        CCore::getMap().setPos(
                            {(float) CCore::getMap().getPos().x - (float) speed,
                             CCore::getMap().getPos().y});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().moveAnimation();
                        break;
                    case animationType::eENDBOT1:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 + (float) speed});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(10);
                        break;
                    case animationType::eENDBOT2:
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMoveDirection(false);
                        break;
                    case animationType::eENDPOINTS:
                        if (CCore::getMap().getMapTime() > 0)
                        {
                            CCore::getMap().setMapTime(CCore::getMap().getMapTime()
                                                       - 1);
                            CCore::getMap().getPlayer().setScore(
                                CCore::getMap().getPlayer().getScore() + 50);
                            if (Game::getMusic().musicStopped)
                            {
                                Game::getMusic().playMusic(
                                    Music::eMusic::mSCORERING);
                            }
                        }
                        else
                        {
                            oldLength[stepID] = 0;
                            music.stopMusic();
                        }
                        CCore::getMap().getFlag()->updateCastleFlag();
                        break;
                    case animationType::eDEATHNOTHING:
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(0);
                        break;
                    case animationType::eDEATHTOP: // DEATH TOP
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(0);
                        break;
                    case animationType::eDEATHBOT: // DEATH BOT
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 + (float) speed});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(0);
                        break;
                    case animationType::eNOTHING: // NOTHING YAY
                        oldLength[stepID] -= 1;
                        break;
                    case animationType::ePLAYPIPERIGHT:
                        CCore::getMap().getPlayer().setPos(
                            {(float) CCore::getMap().getPlayer().getPos().x + (float) speed,
                             CCore::getMap().getPlayer().getPos().y});
                        oldLength[stepID] -= 1;
                        music.playChunk(Music::eChunk::cPIPE);
                        break;
                    case animationType::eLOADINGMENU:
                        oldLength[stepID] -= 1;

                        if (oldLength[stepID] < 2)
                        {
                            CCore::getMap().setInEvent(false);
                            inEvent = false;
                            CCore::getMap().getPlayer().stopMove();

                            menu.getLoadingMenu()->loadingType = true;
                            menu.getLoadingMenu()->updateTime();
                            menu.setViewID(MenuManager::gameState::eGameLoading);
                        }
                        break;
                    case animationType::eGAMEOVER:
                        oldLength[stepID] -= 1;

                        if (oldLength[stepID] < 2)
                        {
                            CCore::getMap().setInEvent(false);
                            inEvent = false;
                            CCore::getMap().getPlayer().stopMove();

                            menu.getLoadingMenu()->loadingType = false;
                            menu.getLoadingMenu()->updateTime();
                            menu.setViewID(MenuManager::gameState::eGameLoading);

                            music.playChunk(Music::eChunk::cGAMEOVER);
                        }
                        break;
                    case animationType::eBOSSEND1:
                        for (int i = CCore::getMap().getMapWidth() - 1; i > 0; i--)
                        {
                            if (CCore::getMap().getMapBlock(i, 6)->getBlockID()
                                == 82)
                            {
                                CCore::getMap().getMapBlock(i, 6)->setBlockID(0);
                                break;
                            }
                        }
                        CCore::getMap().clearPlatforms();
                        music.playChunk(Music::eChunk::cBRIDGEBREAK);
                        oldLength[stepID] = 0;
                        CCore::getMap().getPlayer().setMoveDirection(false);
                        break;
                    case animationType::eBOSSEND2:
                        for (int i = CCore::getMap().getMapWidth() - 1; i > 0; i--)
                        {
                            if (CCore::getMap().getMapBlock(i, 5)->getBlockID()
                                == 79)
                            {
                                CCore::getMap().getMapBlock(i, 5)->setBlockID(0);
                                break;
                            }
                        }
                        for (int i = CCore::getMap().getMapWidth() - 1; i > 0; i--)
                        {
                            if (CCore::getMap().getMapBlock(i, 4)->getBlockID()
                                == 76)
                            {
                                CCore::getMap().getMapBlock(i, 4)->setBlockID(0);
                                break;
                            }
                        }
                        music.playChunk(Music::eChunk::cBRIDGEBREAK);
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eBOSSEND3:
                        for (int i = CCore::getMap().getMapWidth() - 1; i > 0; i--)
                        {
                            if (CCore::getMap().getMapBlock(i, 4)->getBlockID()
                                == 76)
                            {
                                CCore::getMap().getMapBlock(i, 4)->setBlockID(0);
                                break;
                            }
                        }
                        music.playChunk(Music::eChunk::cBRIDGEBREAK);
                        CCore::getMap().getPlayer().setMoveDirection(true);
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eBOSSEND4:
                        music.playChunk(Music::eChunk::cBOWSERFALL);
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eBOTRIGHTBOSS: // BOT & RIGHT
                        CCore::getMap().getPlayer().moveAnimation();
                        CCore::getMap().getPlayer().playerPhysics();
                        CCore::getMap().setPos(
                            {(float) CCore::getMap().getPos().x - (float) speed,
                             CCore::getMap().getPos().y});
                        oldLength[stepID] -= speed;
                        break;
                    case animationType::eBOSSTEXT1:
                        CCore::getMap().addText(
                            {oldLength[stepID], gameState.gameHeight - Grid::HalfTile - 9 * Grid::TileSize},
                            "THANK YOU MARIOz");
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eBOSSTEXT2:
                        CCore::getMap().addText({oldLength[stepID] + Grid::HalfTile,
                                                 gameState.gameHeight - Grid::HalfTile - 7 * Grid::TileSize},
                                                "BUT OUR PRINCESS IS IN");
                        CCore::getMap().addText({oldLength[stepID] + Grid::HalfTile,
                                                 gameState.gameHeight - Grid::HalfTile - 6 * Grid::TileSize},
                                                "ANOTHER CASTLEz");
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eENDGAMEBOSSTEXT1:
                        CCore::getMap().addText(
                            {oldLength[stepID], gameState.gameHeight - Grid::HalfTile - 9 * Grid::TileSize},
                            "THANK YOU MARIOz");
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eENDGAMEBOSSTEXT2:
                        CCore::getMap().addText({oldLength[stepID] + Grid::HalfTile,
                                                 gameState.gameHeight - Grid::HalfTile - 7 * Grid::TileSize},
                                                "YOUR QUEST IS OVER.");
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eMARIOSPRITE1:
                        CCore::getMap().getPlayer().setMarioSpriteID(1);
                        oldLength[stepID] = 0;
                        break;
                    case animationType::eVINE1:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(10);
                        break;
                    case animationType::eVINE2:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        oldLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(11);
                        break;
                    case animationType::eVINESPAWN:
                        CCore::getMap().addVine(
                            {oldLength[stepID], 0},
                            1,
                            newLevelType == 0 || newLevelType == 4 ? 34 : 36);
                        oldLength[stepID] = 0;
                        break;
                    default:
                        break;
                }
            }
            else
            {
                ++stepID;
                time = GameTime::ticks();
            }
        }
        else
        {
            if (!endGame)
            {
                if (GameTime::ticks() >= time + delay)
                {
                    state = false;
                    stepID = 0;
                    newLevel();
                    CCore::getMap().getPlayer().stopMove();
                    if (inEvent)
                    {
                        menu.getLoadingMenu()->updateTime();
                        menu.getLoadingMenu()->loadingType = true;
                        menu.setViewID(MenuManager::gameState::eGameLoading);
                        CCore::getMap().startLevelAnimation();
                    }

                    gameState.keySpace = false;
                }
            }
            else
            {
                CCore::getMap().resetGameData();
                menu.setViewID(MenuManager::gameState::eMainMenu);
                CCore::getMap().setInEvent(false);
                CCore::getMap().getPlayer().stopMove();
                inEvent = false;
                gameState.keySpace = false;
                endGame = false;
                stepID = 0;
            }
        }
    }
    else
    {
        if (newDir.size() > stepID)
        {
            if (newLength[stepID] > 0)
            {
                switch (newDir[stepID])
                {
                    case animationType::eTOP: // TOP
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        newLength[stepID] -= speed;
                        break;
                    case animationType::eBOT:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 + (float) speed});
                        newLength[stepID] -= speed;
                        break;
                    case animationType::eRIGHT:
                        CCore::getMap().getPlayer().setPos(
                            {(float) CCore::getMap().getPlayer().getPos().x + (float) speed,
                             CCore::getMap().getPlayer().getPos().y});
                        newLength[stepID] -= speed;
                        CCore::getMap().getPlayer().moveAnimation();
                        break;
                    case animationType::eLEFT:
                        CCore::getMap().getPlayer().setPos(
                            {(float) CCore::getMap().getPlayer().getPos().x - (float) speed,
                             CCore::getMap().getPlayer().getPos().y});
                        newLength[stepID] -= speed;
                        CCore::getMap().getPlayer().moveAnimation();
                        break;
                    case animationType::ePLAYPIPETOP:
                        newLength[stepID] -= 1;
                        music.playChunk(Music::eChunk::cPIPE);
                        break;
                    case animationType::eNOTHING: // NOTHING YAY
                        newLength[stepID] -= 1;
                        break;
                    case animationType::eVINE1:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        newLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(10);
                        break;
                    case animationType::eVINE2:
                        CCore::getMap().getPlayer().setPos(
                            {CCore::getMap().getPlayer().getPos().x,
                             (float) CCore::getMap().getPlayer().getPos().y
                                 - (float) speed});
                        newLength[stepID] -= speed;
                        CCore::getMap().getPlayer().setMarioSpriteID(11);
                        break;
                    default:
                        break;
                }
            }
            else
            {
                ++stepID;
            }
        }
        else
        {
            CCore::getMap().setInEvent(false);
            CCore::getMap().getPlayer().stopMove();
            music.changeMusic(true, true);
            inEvent = false;
            gameState.keySpace = false;
            CCore::resetKeys();
        }
    }
}

void Event::end()
{
    if (CCore::getMap().getFlag() != NULL
        && CCore::getMap().getFlag()->pos.y
               < Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize - 4)
    {
        CCore::getMap().getFlag()->update();
    }
}

void Event::newLevel()
{
    auto& menu = Game::getMM();
    CCore::getMap().setPos({(float) newMapXPos, CCore::getMap().getPos().y});
    CCore::getMap().getPlayer().setPos(
        {(float) newPlayerXPos, CCore::getMap().getPlayer().getPos().y});
    CCore::getMap().getPlayer().setPos(
        {CCore::getMap().getPlayer().getPos().x, (float) newPlayerYPos});
    CCore::getMap().setMoveMap(newMoveMap);
    if (CCore::getMap().getCurrentLevelID() != newCurrentLevel)
    {
        menu.getLoadingMenu()->updateTime();
        menu.getLoadingMenu()->loadingType = true;
        menu.setViewID(MenuManager::gameState::eGameLoading);
        CCore::getMap().getPlayer().setCoins(0);
    }
    CCore::getMap().setCurrentLevelID(newCurrentLevel);
    CCore::getMap().setLevelType(newLevelType);
    if (newUnderWater)
    {
        CCore::getMap().getPlayer().resetRun();
    }
    CCore::getMap().setUnderWater(newUnderWater);

    CCore::getMap().lockMinions();
}

void Event::resetData()
{
    newDir.clear();
    newLength.clear();
    oldDir.clear();
    oldLength.clear();
    resetRedraw();

    eventTypeID = eventType::eNormal;

    state = true;
    stepID = 0;
    inEvent = false;
    endGame = false;
    newUnderWater = false;
}

void Event::resetRedraw()
{
    reDrawX.clear();
    reDrawY.clear();
}