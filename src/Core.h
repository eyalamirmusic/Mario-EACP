#pragma once

#include "Map.h"
#include "Renderer.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

#include <cstdint>

class CCore
{
private:
    // ----- Methods

    void menuKeyDown(uint16_t key, bool canRebind);
    void menuKeyUp(uint16_t key);
    void playerKeyDown(uint16_t key);
    void playerKeyUp(uint16_t key);

    void pauseGame();

public:
    // Loads the game's textures through the renderer
    explicit CCore(Renderer& renderer);

    // Whether keys currently drive the player rather than a menu
    bool inGameplayView();

    // ----- Input handlers (keys are EACP KeyCode values)
    // canRebind: whether the options menu may take the key as a new binding
    // (false for the keys a gamepad stands in for)
    void onKeyDown(uint16_t key, bool canRebind = true);
    void onKeyUp(uint16_t key);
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
