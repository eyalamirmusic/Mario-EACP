#include "CFG.h"
#include "Keys.h"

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
    return GameKey::toString(keyID);
}