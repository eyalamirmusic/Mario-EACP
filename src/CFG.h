#pragma once

#include "Text.h"
#include "MenuManager.h"
#include "Music.h"
#include <ea_data_structures/Pointers/OwningPointer.h>

class CCFG
{
public:
    static std::string getKeyString(int keyID);

    static CIMG& getSMBLOGO();

    static Text& getText();

    static MenuManager& getMM();
    static Music& getMusic();

private:
    static EA::OwningPointer<MenuManager> mm;
    static EA::OwningPointer<Text> text;
    static EA::OwningPointer<CIMG> smblogo;
    static EA::OwningPointer<Music> music;

public:
    static int GAME_WIDTH, GAME_HEIGHT;

    static bool keySpace;

    static int keyIDA, keyIDS, keyIDD, keyIDSpace, keyIDShift;

    static bool canMoveBackward;
};
