#include "CFG.h"

/* ******************************************** */

int CCFG::GAME_WIDTH = 800;
int CCFG::GAME_HEIGHT = 448;

EA::OwningPointer<Text> CCFG::text = new Text();
EA::OwningPointer<CIMG> CCFG::smblogo = new CIMG();

EA::OwningPointer<MenuManager> CCFG::mm = new MenuManager();
EA::OwningPointer<Music> CCFG::music = new Music();

bool CCFG::keySpace = false;

int CCFG::keyIDA = 0;
int CCFG::keyIDD = 0;
int CCFG::keyIDS = 0;
int CCFG::keyIDSpace = 0;
int CCFG::keyIDShift = 0;

bool CCFG::canMoveBackward = true;

/* ******************************************** */

Text& CCFG::getText()
{
    return *text;
}

MenuManager& CCFG::getMM()
{
    return *mm;
}

Music& CCFG::getMusic()
{
    return *music;
}

CIMG& CCFG::getSMBLOGO()
{
    return *smblogo;
}

std::string CCFG::getKeyString(int keyID)
{
    if (keyID >= 97 && keyID <= 122)
    {
        return std::string(1, '0' + (keyID - 32) - 48);
    }

    if (keyID >= 48 && keyID <= 57)
    {
        return std::string(1, '0' + (keyID - 32) - 48);
    }

    switch (keyID)
    {
        case SDLK_ESCAPE:
            return "ESCAPE";
        case SDLK_SPACE:
            return "SPACE";
        case SDLK_LSHIFT:
            return "LSHIFT";
        case SDLK_RSHIFT:
            return "RSHIFT";
        case SDLK_UP:
            return "UP";
        case SDLK_DOWN:
            return "DOWN";
        case SDLK_RIGHT:
            return "RIGHT";
        case SDLK_LEFT:
            return "LEFT";
        case SDLK_LCTRL:
            return "LCTRL";
        case SDLK_RCTRL:
            return "RCTRL";
    }

    return "NONE";
}