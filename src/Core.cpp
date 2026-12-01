#include "header.h"
#include "Core.h"
#include "IMG.h"
#include "CFG.h"
#include "GameTime.h"
#include "Keys.h"
#include "Renderer.h"
#include "Text.h"

namespace KeyCode = eacp::Graphics::KeyCode;

EA::OwningPointer<Map> CCore::map = new Map();
bool CCore::mouseLeftPressed = false;
bool CCore::mouseRightPressed = false;
int CCore::mouseX = 0;
int CCore::mouseY = 0;
bool CCore::quitGame = false;

bool CCore::movePressed = false;
bool CCore::keyMenuPressed = false;
bool CCore::keyS = false;
bool CCore::keyW = false;
bool CCore::keyA = false;
bool CCore::keyD = false;
bool CCore::keyShift = false;
bool CCore::keyAPressed = false;
bool CCore::keyDPressed = false;

CCore::CCore(Renderer& renderer)
{
    auto& state = Game::getGameState();
    quitGame = false;

    map = new Map(renderer);
    Game::getMM().setActiveOption(renderer);
    Game::getSMBLOGO().setIMG("super_mario_bros", renderer);

    Game::getMusic().playMusic();

    keyMenuPressed = movePressed = keyS = keyW = keyA = keyD = keyShift = false;

    keyAPressed = keyDPressed = false;

    mouseX = mouseY = 0;

    state.keyIDA = KeyCode::A;
    state.keyIDS = KeyCode::S;
    state.keyIDD = KeyCode::D;
    state.keyIDSpace = KeyCode::Space;
    state.keyIDShift = KeyCode::Shift;
}

void CCore::tick()
{
    applyMovement();
    update();
    GameTime::advance(TICK_MS);
}

bool CCore::inGameplayView()
{
    const MenuManager::gameState viewID = Game::getMM().getViewID();
    return viewID == MenuManager::gameState::eGame
        || static_cast<int>(viewID) == 7;
}

void CCore::onKeyDown(uint16_t key, bool canRebind)
{
    if (inGameplayView())
    {
        if (!map->getInEvent())
        {
            playerKeyDown(key);
        }
    }
    else
    {
        menuKeyDown(key, canRebind);
    }
}

void CCore::onKeyUp(uint16_t key)
{
    if (inGameplayView())
    {
        if (!map->getInEvent())
        {
            playerKeyUp(key);
        }
    }
    else
    {
        menuKeyUp(key);
    }
}

void CCore::onFocusLost()
{
    if (inGameplayView() && !map->getInEvent())
    {
        pauseGame();
    }
}

void CCore::onMouseMove(int x, int y)
{
    mouseX = x;
    mouseY = y;
}

void CCore::onMouseButton(int button, bool down)
{
    if (button == 0)
    {
        mouseLeftPressed = down;
    }
    else if (button == 1)
    {
        mouseRightPressed = down;
    }
}

void CCore::menuKeyDown(uint16_t key, bool canRebind)
{
    // Escape cancels a rebind whichever device sent it
    if (canRebind || key == KeyCode::Escape)
    {
        Game::getMM().setKey(key);
    }

    switch (key)
    {
        case KeyCode::S:
        case KeyCode::DownArrow:
            if (!keyMenuPressed)
            {
                Game::getMM().keyPressed(MenuDirection::Down);
                keyMenuPressed = true;
            }
            break;
        case KeyCode::W:
        case KeyCode::UpArrow:
            if (!keyMenuPressed)
            {
                Game::getMM().keyPressed(MenuDirection::Up);
                keyMenuPressed = true;
            }
            break;
        case KeyCode::Return:
            if (!keyMenuPressed)
            {
                Game::getMM().enter();
                keyMenuPressed = true;
            }
            break;
        case KeyCode::Escape:
            if (!keyMenuPressed)
            {
                Game::getMM().escape();
                keyMenuPressed = true;
            }
            break;
        case KeyCode::LeftArrow:
        case KeyCode::D:
            if (!keyMenuPressed)
            {
                Game::getMM().keyPressed(MenuDirection::Left);
                keyMenuPressed = true;
            }
            break;
        case KeyCode::RightArrow:
        case KeyCode::A:
            if (!keyMenuPressed)
            {
                Game::getMM().keyPressed(MenuDirection::Right);
                keyMenuPressed = true;
            }
            break;
    }
}

void CCore::menuKeyUp(uint16_t key)
{
    switch (key)
    {
        case KeyCode::S:
        case KeyCode::DownArrow:
        case KeyCode::W:
        case KeyCode::UpArrow:
        case KeyCode::Return:
        case KeyCode::Escape:
        case KeyCode::A:
        case KeyCode::RightArrow:
        case KeyCode::LeftArrow:
        case KeyCode::D:
            keyMenuPressed = false;
            break;
        default:
            break;
    }
}

void CCore::pauseGame()
{
    auto& music = Game::getMusic();
    auto& menu = Game::getMM();
    menu.resetActiveOptionID(MenuManager::gameState::ePasue);
    menu.setViewID(MenuManager::gameState::ePasue);
    music.playChunk(Music::eChunk::cPASUE);
    music.pauseMusic();
}

void CCore::playerKeyUp(uint16_t key)
{
    auto& state = Game::getGameState();
    if (key == state.keyIDD)
    {
        if (firstDir)
        {
            firstDir = false;
        }

        keyDPressed = false;
    }

    if (key == state.keyIDS)
    {
        map->getPlayer().setSquat(false);
        keyS = false;
    }

    if (key == state.keyIDA)
    {
        if (!firstDir)
        {
            firstDir = true;
        }

        keyAPressed = false;
    }

    if (key == state.keyIDSpace)
    {
        state.keySpace = false;
    }

    if (key == state.keyIDShift)
    {
        if (keyShift)
        {
            map->getPlayer().resetRun();
            keyShift = false;
        }
    }

    switch (key)
    {
        case KeyCode::Return:
        case KeyCode::Escape:
            keyMenuPressed = false;
            break;
    }
}

void CCore::playerKeyDown(uint16_t key)
{
    auto& state = Game::getGameState();
    auto& menu = Game::getMM();
    if (key == state.keyIDD)
    {
        keyDPressed = true;
        if (!keyAPressed)
        {
            firstDir = true;
        }
    }

    if (key == state.keyIDS)
    {
        if (!keyS)
        {
            keyS = true;
            if (!map->getUnderWater() && !map->getPlayer().getInLevelAnimation())
                map->getPlayer().setSquat(true);
        }
    }

    if (key == state.keyIDA)
    {
        keyAPressed = true;
        if (!keyDPressed)
        {
            firstDir = false;
        }
    }

    if (key == state.keyIDSpace)
    {
        if (!state.keySpace)
        {
            map->getPlayer().jump();
            state.keySpace = true;
        }
    }

    if (key == state.keyIDShift)
    {
        if (!keyShift)
        {
            map->getPlayer().startRun();
            keyShift = true;
        }
    }

    switch (key)
    {
        case KeyCode::Return:
            if (!keyMenuPressed)
            {
                Game::getMM().enter();
                keyMenuPressed = true;
            }
            break;
        case KeyCode::Escape:
            if (!keyMenuPressed && menu.getViewID() == MenuManager::gameState::eGame)
            {
                pauseGame();
                keyMenuPressed = true;
            }
            break;
    }
}

void CCore::applyMovement()
{
    if (!inGameplayView())
    {
        return;
    }

    if (map->getInEvent())
    {
        resetMove();
        return;
    }

    if (keyAPressed)
    {
        if (!map->getPlayer().getMove() && firstDir == false
            && !map->getPlayer().getChangeMoveDirection()
            && !map->getPlayer().getSquat())
        {
            map->getPlayer().startMove();
            map->getPlayer().setMoveDirection(false);
        }
        else if (!keyDPressed && map->getPlayer().getMoveSpeed() > 0
                 && firstDir != map->getPlayer().getMoveDirection())
        {
            map->getPlayer().setChangeMoveDirection();
        }
    }

    if (keyDPressed)
    {
        if (!map->getPlayer().getMove() && firstDir == true
            && !map->getPlayer().getChangeMoveDirection()
            && !map->getPlayer().getSquat())
        {
            map->getPlayer().startMove();
            map->getPlayer().setMoveDirection(true);
        }
        else if (!keyAPressed && map->getPlayer().getMoveSpeed() > 0
                 && firstDir != map->getPlayer().getMoveDirection())
        {
            map->getPlayer().setChangeMoveDirection();
        }
    }

    if (map->getPlayer().getMove() && !keyAPressed && !keyDPressed)
    {
        map->getPlayer().resetMove();
    }
}

void CCore::resetKeys()
{
    movePressed = keyMenuPressed = keyS = keyW = keyA = keyD =
        Game::getGameState().keySpace = keyShift = keyAPressed = keyDPressed = false;
}

void CCore::update()
{
    Game::getMM().update();
}

void CCore::draw(Renderer& renderer)
{
    Game::getMM().draw(renderer);
}

void CCore::resetMove()
{
    keyAPressed = keyDPressed = false;
}

Map& CCore::getMap()
{
    return *map;
}