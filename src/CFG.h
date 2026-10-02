#pragma once

#include "Text.h"
#include "IMG.h"
#include "MenuManager.h"
#include "Music.h"
#include "Keys.h"
#include <cstdint>
#include <string>

namespace Game
{
// Every shared game-wide global lives here as a plain public member. The struct
// is owned by a single lazily-constructed singleton (see getGameState() in
// CFG.cpp), so all members are built on first use, after main() — essential for
// Music, whose constructor loads sounds that another translation unit's static
// initializer registers (constructing during static init would race that
// registrar and load all audio as null).
struct GameState
{
    int gameWidth = 800;
    int gameHeight = 448;

    bool keySpace = false;

    // EACP KeyCode values; set to their defaults by CCore.
    uint16_t keyIDA = unboundKey;
    uint16_t keyIDD = unboundKey;
    uint16_t keyIDS = unboundKey;
    uint16_t keyIDSpace = unboundKey;
    uint16_t keyIDShift = unboundKey;

    bool canMoveBackward = true;

    Text text;
    CIMG smblogo;
    MenuManager mm;
    Music music;
};

GameState& getGameState();

// Convenience accessors for the most frequently used members.
Text& getText();
MenuManager& getMM();
Music& getMusic();
CIMG& getSMBLOGO();

std::string getKeyString(uint16_t keyID);
} // namespace Game
