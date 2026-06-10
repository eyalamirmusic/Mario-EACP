#include "header.h"
#include "Core.h"
#include "IMG.h"
#include "CFG.h"
#include "Keys.h"
#include "Renderer.h"
#include "Text.h"
#include "SDL_mixer.h"
#include "SDL_image.h"
#include <ResEmbed/ResEmbed.h>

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

CCore::CCore()
{
    quitGame = false;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_AUDIO);

    window = SDL_CreateWindow("uMario - www.LukaszJakowski.pl",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              CCFG::GAME_WIDTH,
                              CCFG::GAME_HEIGHT,
                              SDL_WINDOW_SHOWN);

    if (window == NULL)
    {
        quitGame = true;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    drawRenderer = new Renderer(*renderer);

    // ----- ICO
    auto res = ResEmbed::get("ico.png", "Images");
    SDL_Surface* loadedSurface =
        IMG_Load_RW(SDL_RWFromConstMem(res.asRaw(), res.getSize()), 1);
    SDL_SetColorKey(
        loadedSurface, SDL_TRUE, SDL_MapRGB(loadedSurface->format, 255, 0, 255));

    SDL_SetWindowIcon(window, loadedSurface);
    SDL_FreeSurface(loadedSurface);

    mainEvent = new SDL_Event();
    // ----- ICO

    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    map = new Map(*drawRenderer);
    CCFG::getMM().setActiveOption(*drawRenderer);
    CCFG::getSMBLOGO().setIMG("super_mario_bros", *drawRenderer);

    CCFG::getMusic().playMusic();

    keyMenuPressed = movePressed = keyS = keyW = keyA = keyD = keyShift = false;

    keyAPressed = keyDPressed = false;

    mouseX = mouseY = 0;

    CCFG::keyIDA = 'a';
    CCFG::keyIDS = 's';
    CCFG::keyIDD = 'd';
    CCFG::keyIDSpace = GameKey::Space;
    CCFG::keyIDShift = GameKey::LShift;
}

CCore::~CCore()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}

void CCore::mainLoop()
{
    while (!quitGame && mainEvent->type != SDL_QUIT)
    {
        frameTime = SDL_GetTicks();
        SDL_PollEvent(mainEvent);
        SDL_RenderClear(renderer);

        drawRenderer->fillRect({0, 0, CCFG::GAME_WIDTH, CCFG::GAME_HEIGHT},
                               CCFG::getMM().getBackgroundColor());

        input();
        mouseInput();
        update();
        draw();

        SDL_RenderPresent(renderer);

        if (SDL_GetTicks() - frameTime < MIN_FRAME_TIME)
        {
            SDL_Delay(MIN_FRAME_TIME - (SDL_GetTicks() - frameTime));
        }
    }
}

void CCore::input()
{
    switch (CCFG::getMM().getViewID())
    {
        case 2:
        case 7:
            if (!map->getInEvent())
            {
                inputPlayer();
            }
            else
            {
                resetMove();
            }
            break;
        default:
            inputMenu();
            break;
    }
}

// Boundary between SDL keycodes and Mario-owned GameKey values; the only
// place SDLK constants remain until the EACP cutover.
static int translateKey(SDL_Keycode sym)
{
    switch (sym)
    {
        case SDLK_RETURN:
        case SDLK_KP_ENTER:
            return GameKey::Return;
        case SDLK_ESCAPE:
            return GameKey::Escape;
        case SDLK_LSHIFT:
            return GameKey::LShift;
        case SDLK_RSHIFT:
            return GameKey::RShift;
        case SDLK_LCTRL:
            return GameKey::LCtrl;
        case SDLK_RCTRL:
            return GameKey::RCtrl;
        case SDLK_UP:
            return GameKey::Up;
        case SDLK_DOWN:
            return GameKey::Down;
        case SDLK_LEFT:
            return GameKey::Left;
        case SDLK_RIGHT:
            return GameKey::Right;
        default:
            if (sym >= 32 && sym < 127)
            {
                return (int) sym;
            }
            return GameKey::None;
    }
}

void CCore::inputMenu()
{
    if (mainEvent->type == SDL_KEYDOWN)
    {
        const int key = translateKey(mainEvent->key.keysym.sym);
        CCFG::getMM().setKey(key);

        switch (key)
        {
            case 's':
            case GameKey::Down:
                if (!keyMenuPressed)
                {
                    CCFG::getMM().keyPressed(2);
                    keyMenuPressed = true;
                }
                break;
            case 'w':
            case GameKey::Up:
                if (!keyMenuPressed)
                {
                    CCFG::getMM().keyPressed(0);
                    keyMenuPressed = true;
                }
                break;
            case GameKey::Return:
                if (!keyMenuPressed)
                {
                    CCFG::getMM().enter();
                    keyMenuPressed = true;
                }
                break;
            case GameKey::Escape:
                if (!keyMenuPressed)
                {
                    CCFG::getMM().escape();
                    keyMenuPressed = true;
                }
                break;
            case GameKey::Left:
            case 'd':
                if (!keyMenuPressed)
                {
                    CCFG::getMM().keyPressed(3);
                    keyMenuPressed = true;
                }
                break;
            case GameKey::Right:
            case 'a':
                if (!keyMenuPressed)
                {
                    CCFG::getMM().keyPressed(1);
                    keyMenuPressed = true;
                }
                break;
        }
    }

    if (mainEvent->type == SDL_KEYUP)
    {
        switch (translateKey(mainEvent->key.keysym.sym))
        {
            case 's':
            case GameKey::Down:
            case 'w':
            case GameKey::Up:
            case GameKey::Return:
            case GameKey::Escape:
            case 'a':
            case GameKey::Right:
            case GameKey::Left:
            case 'd':
                keyMenuPressed = false;
                break;
            default:
                break;
        }
    }
}

void CCore::pauseGame()
{
    CCFG::getMM().resetActiveOptionID(CCFG::getMM().ePasue);
    CCFG::getMM().setViewID(CCFG::getMM().ePasue);
    CCFG::getMusic().playChunk(CCFG::getMusic().cPASUE);
    CCFG::getMusic().pauseMusic();
}

void CCore::inputPlayer()
{
    if (mainEvent->type == SDL_WINDOWEVENT)
    {
        switch (mainEvent->window.event)
        {
            case SDL_WINDOWEVENT_FOCUS_LOST:
                pauseGame();
                break;
        }
    }

    if (mainEvent->type == SDL_KEYUP)
    {
        const int key = translateKey(mainEvent->key.keysym.sym);

        if (key == CCFG::keyIDD)
        {
            if (firstDir)
            {
                firstDir = false;
            }

            keyDPressed = false;
        }

        if (key == CCFG::keyIDS)
        {
            map->getPlayer().setSquat(false);
            keyS = false;
        }

        if (key == CCFG::keyIDA)
        {
            if (!firstDir)
            {
                firstDir = true;
            }

            keyAPressed = false;
        }

        if (key == CCFG::keyIDSpace)
        {
            CCFG::keySpace = false;
        }

        if (key == CCFG::keyIDShift)
        {
            if (keyShift)
            {
                map->getPlayer().resetRun();
                keyShift = false;
            }
        }
        switch (key)
        {
            case GameKey::Return:
            case GameKey::Escape:
                keyMenuPressed = false;
                break;
        }
    }

    if (mainEvent->type == SDL_KEYDOWN)
    {
        const int key = translateKey(mainEvent->key.keysym.sym);

        if (key == CCFG::keyIDD)
        {
            keyDPressed = true;
            if (!keyAPressed)
            {
                firstDir = true;
            }
        }

        if (key == CCFG::keyIDS)
        {
            if (!keyS)
            {
                keyS = true;
                if (!map->getUnderWater() && !map->getPlayer().getInLevelAnimation())
                    map->getPlayer().setSquat(true);
            }
        }

        if (key == CCFG::keyIDA)
        {
            keyAPressed = true;
            if (!keyDPressed)
            {
                firstDir = false;
            }
        }

        if (key == CCFG::keyIDSpace)
        {
            if (!CCFG::keySpace)
            {
                map->getPlayer().jump();
                CCFG::keySpace = true;
            }
        }

        if (key == CCFG::keyIDShift)
        {
            if (!keyShift)
            {
                map->getPlayer().startRun();
                keyShift = true;
            }
        }

        switch (key)
        {
            case GameKey::Return:
                if (!keyMenuPressed)
                {
                    CCFG::getMM().enter();
                    keyMenuPressed = true;
                }
            case GameKey::Escape:
                if (!keyMenuPressed
                    && CCFG::getMM().getViewID() == CCFG::getMM().eGame)
                {
                    pauseGame();
                    keyMenuPressed = true;
                }
                break;
        }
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

void CCore::mouseInput()
{
    switch (mainEvent->type)
    {
        case SDL_MOUSEBUTTONDOWN:
        {
            switch (mainEvent->button.button)
            {
                case SDL_BUTTON_LEFT:
                    mouseLeftPressed = true;
                    break;
                case SDL_BUTTON_RIGHT:
                    mouseRightPressed = true;
                    break;
            }
            break;
        }
        case SDL_MOUSEMOTION:
        {
            SDL_GetMouseState(&mouseX, &mouseY);
            break;
        }
        case SDL_MOUSEBUTTONUP:
        {
            switch (mainEvent->button.button)
            {
                case SDL_BUTTON_LEFT:
                    mouseLeftPressed = false;
                    break;
                case SDL_BUTTON_RIGHT:
                    mouseRightPressed = false;
                    break;
            }
            break;
        }
        case SDL_MOUSEWHEEL:
            break;
    }
}

void CCore::resetKeys()
{
    movePressed = keyMenuPressed = keyS = keyW = keyA = keyD = CCFG::keySpace =
        keyShift = keyAPressed = keyDPressed = false;
}

void CCore::update()
{
    CCFG::getMM().update();
}

void CCore::draw()
{
    CCFG::getMM().draw(*drawRenderer);
}

void CCore::resetMove()
{
    keyAPressed = keyDPressed = false;
}

Map& CCore::getMap()
{
    return *map;
}