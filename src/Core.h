#pragma once

#include "Map.h"
#include "Renderer.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

struct SDL_Window;
union SDL_Event;

class CCore
{
private:
    // ----- Methods

    // SDL pump: translates and dispatches to the handlers below.
    // Dies at the EACP cutover, where View callbacks feed them instead.
    void pollEvents();

    void menuKeyDown(int key);
    void menuKeyUp(int key);
    void playerKeyDown(int key);
    void playerKeyUp(int key);

    bool inGameplayView();

    void pauseGame();

public:
    CCore();
    ~CCore();

    void mainLoop();

    // ----- Input handlers (keys are GameKey values)
    void onKeyDown(int key);
    void onKeyUp(int key);
    void onMouseMove(int x, int y);
    void onMouseButton(int button, bool down);
    void onFocusLost();

    // Per-tick A/D movement resolution; runs every logic tick, not per event.
    void applyMovement();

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
