#pragma once

#include "Map.h"
#include "Renderer.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

class CCore
{
private:
    // ----- Methods

    void input();
    void mouseInput();
    void inputPlayer();
    void inputMenu();

    void pauseGame();

public:
    CCore();
    ~CCore();

    void mainLoop();

    void update();
    void draw();

    void resetMove();
    static void resetKeys();

    /* ----- get & set ----- */
    static Map& getMap();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    EA::OwningPointer<Renderer> drawRenderer;
    EA::OwningPointer<SDL_Event> mainEvent;

    // ----- FPS -----

    long frameTime;
    static const int MIN_FRAME_TIME = 16;

    // ----- FPS -----

    // ----- INPUT
    static bool movePressed, keyMenuPressed, keyS, keyW, keyA, keyD, keyShift;

    static bool keyAPressed, keyDPressed;
    // ----- true = RIGHT, false = LEFT
    bool firstDir = false;

    // ----- INPUT

    static EA::OwningPointer<Map> map;

public:
    static bool quitGame;

    static bool mouseLeftPressed, mouseRightPressed;
    static int mouseX, mouseY;
};
