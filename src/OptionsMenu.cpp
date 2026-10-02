#include "OptionsMenu.h"
#include "CFG.h"
#include "Core.h"
#include "Keys.h"
#include "Renderer.h"
#include "Grid.h"

OptionsMenu::OptionsMenu()
{
    addOption("VOLUME", 73, 65);
    addOption("LEFT", 73, 89);
    addOption("DOWN", 73, 113);
    addOption("RIGHT", 73, 137);
    addOption("JUMP", 73, 161);
    addOption("RUN", 73, 185);
    addOption("CAN MOVE BACKWARD", 73, 209);
    addOption("MAIN MENU", 73, 257);
}

void OptionsMenu::update()
{
    if (resetSetKey)
    {
        inSetKey = false;
        resetSetKey = false;
    }
}

void OptionsMenu::draw(Renderer& renderer)
{
    auto& state = Game::getGameState();
    auto& text = Game::getText();
    drawFramedRect(renderer, rect, {4, 4, 4, 235});

    drawHighlightedOptions(renderer, false);

    renderer.fillRect(volumeBG, {4, 4, 4, 245});

    const int volumeShade = activeMenuOption == 0 ? 150 : 90;
    renderer.fillRect(volume, {volumeShade, volumeShade, volumeShade, 255});

    if (activeMenuOption == 0)
    {
        renderer.drawRect(volumeBG, Colors::White);
    }
    else
    {
        renderer.drawRect(volumeBG, {160, 160, 160, 55});
    }

    text.draw(renderer,
              Game::getKeyString(state.keyIDA),
              185,
              89,
              16,
              activeMenuOption == 1 ? 255 : 90,
              activeMenuOption == 1 ? 255 : 90,
              activeMenuOption == 1 ? 255 : 90);
    text.draw(renderer,
              Game::getKeyString(state.keyIDS),
              185,
              113,
              16,
              activeMenuOption == 2 ? 255 : 90,
              activeMenuOption == 2 ? 255 : 90,
              activeMenuOption == 2 ? 255 : 90);
    text.draw(renderer,
              Game::getKeyString(state.keyIDD),
              185,
              137,
              16,
              activeMenuOption == 3 ? 255 : 90,
              activeMenuOption == 3 ? 255 : 90,
              activeMenuOption == 3 ? 255 : 90);
    text.draw(renderer,
              Game::getKeyString(state.keyIDSpace),
              185,
              161,
              16,
              activeMenuOption == 4 ? 255 : 90,
              activeMenuOption == 4 ? 255 : 90,
              activeMenuOption == 4 ? 255 : 90);
    text.draw(renderer,
              Game::getKeyString(state.keyIDShift),
              185,
              185,
              16,
              activeMenuOption == 5 ? 255 : 90,
              activeMenuOption == 5 ? 255 : 90,
              activeMenuOption == 5 ? 255 : 90);

    text.draw(renderer,
              state.canMoveBackward ? "TRUE" : "FALSE",
              357,
              209,
              16,
              activeMenuOption == 6 ? 255 : 90,
              activeMenuOption == 6 ? 255 : 90,
              activeMenuOption == 6 ? 255 : 90);

    if (inSetKey)
    {
        drawFramedRect(renderer, setKeyRect, {20, 20, 20, 245});

        text.draw(renderer,
                  "PRESS KEY FOR " + mo[activeMenuOption]->getText(),
                  92,
                  setKeyRect.y + Grid::HalfTile,
                  16,
                  255,
                  255,
                  255);
        text.draw(renderer,
                  "PRESS ESC TO CANCEL",
                  92,
                  setKeyRect.y + 40,
                  16,
                  255,
                  255,
                  255);
    }
}

void OptionsMenu::enter()
{
    auto& state = Game::getGameState();
    auto& music = Game::getMusic();
    auto& menu = Game::getMM();
    switch (activeMenuOption)
    {
        case 0:
            music.playChunk(Music::eChunk::cCOIN);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            inSetKey = true;
            break;
        case 6:
            state.canMoveBackward = !state.canMoveBackward;
            break;
        case 7:
            CCore::getMap().resetGameData();
            menu.setViewID(MenuManager::gameState::eMainMenu);
            break;
    }
}

void OptionsMenu::escape()
{
    auto& menu = Game::getMM();
    if (inSetKey)
    {
        resetSetKey = true;
    }
    else
    {
        if (escapeToMainMenu)
        {
            CCore::getMap().resetGameData();
            menu.setViewID(MenuManager::gameState::eMainMenu);
        }
        else
        {
            menu.setViewID(MenuManager::gameState::ePasue);
        }
    }
}

static void setKeyBinding(uint16_t& targetKey, uint16_t keyID)
{
    auto& state = Game::getGameState();
    uint16_t* allKeys[] = {&state.keyIDA,
                           &state.keyIDS,
                           &state.keyIDD,
                           &state.keyIDSpace,
                           &state.keyIDShift};

    for (uint16_t* key: allKeys)
    {
        if (*key == keyID)
        {
            *key = unboundKey;
        }
    }

    targetKey = keyID;
}

void OptionsMenu::setKey(uint16_t keyID)
{
    using namespace eacp::Graphics;

    auto& state = Game::getGameState();
    if (inSetKey && keyID != KeyCode::Return && keyID != KeyCode::Escape)
    {
        switch (activeMenuOption)
        {
            case 1:
                setKeyBinding(state.keyIDA, keyID);
                break;
            case 2:
                setKeyBinding(state.keyIDS, keyID);
                break;
            case 3:
                setKeyBinding(state.keyIDD, keyID);
                break;
            case 4:
                setKeyBinding(state.keyIDSpace, keyID);
                break;
            case 5:
                setKeyBinding(state.keyIDShift, keyID);
                break;
        }
        resetSetKey = true;
    }
    else if (keyID == KeyCode::Escape)
    {
        resetSetKey = true;
    }
}

void OptionsMenu::updateActiveButton(MenuDirection dir)
{
    auto& music = Game::getMusic();
    if (activeMenuOption == 0 && (dir == MenuDirection::Right || dir == MenuDirection::Left))
    {
        switch (dir)
        {
            case MenuDirection::Right:
                if (music.getVolume() < 100)
                {
                    Game::getMusic().setVolume(Game::getMusic().getVolume() + 5);
                }
                else
                {
                    music.setVolume(100);
                }
                break;
            case MenuDirection::Left:
                if (music.getVolume() > 0)
                {
                    Game::getMusic().setVolume(Game::getMusic().getVolume() - 5);
                }
                else
                {
                    music.setVolume(0);
                }
                break;
            default:
                break;
        }
        updateVolumeRect();
        music.playChunk(Music::eChunk::cCOIN);
    }
    if (!inSetKey)
    {
        Menu::updateActiveButton(dir);
    }
}

void OptionsMenu::updateVolumeRect()
{
    volume.w = Game::getMusic().getVolume() * 2;
}

void OptionsMenu::setEscapeToMainMenu(bool escapeToMainMenuToUse)
{
    escapeToMainMenu = escapeToMainMenuToUse;
}