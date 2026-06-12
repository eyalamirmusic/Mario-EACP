#include "CFG.h"
#include "Keys.h"
#include "eacp/Core/Utils/Singleton.h"

namespace Game
{
GameState& getGameState()
{
    return eacp::Singleton::get<GameState>();
}

Text& getText()
{
    return getGameState().text;
}

MenuManager& getMM()
{
    return getGameState().mm;
}

Music& getMusic()
{
    return getGameState().music;
}

CIMG& getSMBLOGO()
{
    return getGameState().smblogo;
}

std::string getKeyString(int keyID)
{
    return GameKey::toString(keyID);
}
} // namespace Game
