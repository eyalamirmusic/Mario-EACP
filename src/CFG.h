#pragma once

#include "Text.h"
#include "MenuManager.h"
#include "Music.h"

class CCFG
{
public:
    CCFG();
    ~CCFG();

    static std::string getKeyString(int keyID);

    static CIMG* getSMBLOGO();

    static Text* getText();

    static MenuManager* getMM();
    static Music* getMusic();

private:
    static MenuManager* oMM;
    static Text* oText;
    static CIMG* tSMBLOGO;
    static Music* oMusic;

public:
    static int GAME_WIDTH, GAME_HEIGHT;

    static bool keySpace;

    static int keyIDA, keyIDS, keyIDD, keyIDSpace, keyIDShift;

    static bool canMoveBackward;
};
