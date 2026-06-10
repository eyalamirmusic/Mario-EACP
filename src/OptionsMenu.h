#pragma once

#include "Menu.h"

class OptionsMenu : public Menu
{
public:
    OptionsMenu();
    ~OptionsMenu();

    void Update();
    void Draw(SDL_Renderer* rR);

    void enter();
    void escape();
    void setKey(int keyID);

    void updateActiveButton(int iDir);

    void updateVolumeRect();

    void setEscapeToMainMenu(bool escapeToMainMenuToUse);

private:
    SDL_Rect rRect;
    SDL_Rect rSetKeyRect;
    SDL_Rect rVolumeBG;
    SDL_Rect rVolume;

    bool inSetKey, resetSetKey;

    bool escapeToMainMenu;
};
