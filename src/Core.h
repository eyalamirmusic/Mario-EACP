#pragma once

#include "Map.h"
#include "Renderer.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

class CCore
{
private:
    // ----- Methods

    void menuKeyDown(int key);
    void menuKeyUp(int key);
    void playerKeyDown(int key);
    void playerKeyUp(int key);

    bool inGameplayView();

    void pauseGame();

public:
    // Loads the game's textures through the renderer
    explicit CCore(Renderer& renderer);

    // ----- Input handlers (keys are GameKey values)
    void onKeyDown(int key);
    void onKeyUp(int key);
    void onMouseMove(int x, int y);
    void onMouseButton(int button, bool down);
    void onFocusLost();

    // One fixed 60Hz logic step: movement, game update, game clock
    void tick();

    void update();
    void draw(Renderer& renderer);

    // Per-tick A/D movement resolution; runs every logic tick, not per event.
    void applyMovement();

    void resetMove();
    static void resetKeys();

    /* ----- get & set ----- */
    static Map& getMap();

private:
    static const int TICK_MS = 16;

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
