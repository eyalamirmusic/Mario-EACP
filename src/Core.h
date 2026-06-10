#pragma once

#include "Map.h"

class CCore
{
private:
    // ----- Methods

    void Input();
    void MouseInput();
    void InputPlayer();
    void InputMenu();

public:
    CCore();
    ~CCore();

    void mainLoop();

    void Update();
    void Draw();

    void resetMove();
    static void resetKeys();

    /* ----- get & set ----- */
    static Map* getMap();

private:
    SDL_Window* window;
    SDL_Renderer* rR;
    SDL_Event* mainEvent;

    // ----- FPS -----

    long frameTime;
    static const int MIN_FRAME_TIME = 16;

    unsigned long lFPSTime;
    int iNumOfFPS, iFPS;

    // ----- FPS -----

    // ----- INPUT
    static bool movePressed, keyMenuPressed, keyS, keyW, keyA, keyD, keyShift;

    static bool keyAPressed, keyDPressed;
    // ----- true = RIGHT, false = LEFT
    bool firstDir;

    // ----- INPUT

    static Map* oMap;

public:
    static bool quitGame;

    static bool mouseLeftPressed, mouseRightPressed;
    static int mouseX, mouseY;
};
