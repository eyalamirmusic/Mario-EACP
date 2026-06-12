#pragma once

#include "Text.h"
#include "IMG.h"
#include "MenuManager.h"
#include "Music.h"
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

    int keyIDA = 0;
    int keyIDD = 0;
    int keyIDS = 0;
    int keyIDSpace = 0;
    int keyIDShift = 0;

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

std::string getKeyString(int keyID);
} // namespace Game
