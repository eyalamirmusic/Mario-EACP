#include "OptionsMenu.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

OptionsMenu::OptionsMenu()
{
    mo.createNew("VOLUME", 73, 65);
    mo.createNew("LEFT", 73, 89);
    mo.createNew("DOWN", 73, 113);
    mo.createNew("RIGHT", 73, 137);
    mo.createNew("JUMP", 73, 161);
    mo.createNew("RUN", 73, 185);
    mo.createNew("CAN MOVE BACKWARD", 73, 209);
    mo.createNew("MAIN MENU", 73, 257);

    numOfMenuOptions = mo.size();
}

/* ******************************************** */

void OptionsMenu::update()
{
    if (resetSetKey)
    {
        inSetKey = false;
        resetSetKey = false;
    }
}

void OptionsMenu::draw(SDL_Renderer& renderer)
{
    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(&renderer, 4, 4, 4, 235);
    SDL_RenderFillRect(&renderer, &rect);
    SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
    rect.x += 1;
    rect.y += 1;
    rect.h -= 2;
    rect.w -= 2;
    SDL_RenderDrawRect(&renderer, &rect);
    rect.x -= 1;
    rect.y -= 1;
    rect.h += 2;
    rect.w += 2;

    for (int i = 0; i < mo.size(); i++)
    {
        if (i == activeMenuOption)
        {
            CCFG::getText().draw(renderer,
                                 mo[i]->getText(),
                                 mo[i]->getXPos(),
                                 mo[i]->getYPos(),
                                 16,
                                 255,
                                 255,
                                 255);
        }
        else
        {
            CCFG::getText().draw(renderer,
                                 mo[i]->getText(),
                                 mo[i]->getXPos(),
                                 mo[i]->getYPos(),
                                 16,
                                 90,
                                 90,
                                 90);
        }
    }

    SDL_SetRenderDrawColor(&renderer, 4, 4, 4, 245);
    SDL_RenderFillRect(&renderer, &volumeBG);

    SDL_SetRenderDrawColor(&renderer,
                           activeMenuOption == 0 ? 150 : 90,
                           activeMenuOption == 0 ? 150 : 90,
                           activeMenuOption == 0 ? 150 : 90,
                           255);
    SDL_RenderFillRect(&renderer, &volume);

    if (activeMenuOption == 0)
    {
        SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(&renderer, &volumeBG);
    }
    else
    {
        SDL_SetRenderDrawColor(&renderer, 160, 160, 160, 55);
        SDL_RenderDrawRect(&renderer, &volumeBG);
    }

    CCFG::getText().draw(renderer,
                         CCFG::getKeyString(CCFG::keyIDA),
                         185,
                         89,
                         16,
                         activeMenuOption == 1 ? 255 : 90,
                         activeMenuOption == 1 ? 255 : 90,
                         activeMenuOption == 1 ? 255 : 90);
    CCFG::getText().draw(renderer,
                         CCFG::getKeyString(CCFG::keyIDS),
                         185,
                         113,
                         16,
                         activeMenuOption == 2 ? 255 : 90,
                         activeMenuOption == 2 ? 255 : 90,
                         activeMenuOption == 2 ? 255 : 90);
    CCFG::getText().draw(renderer,
                         CCFG::getKeyString(CCFG::keyIDD),
                         185,
                         137,
                         16,
                         activeMenuOption == 3 ? 255 : 90,
                         activeMenuOption == 3 ? 255 : 90,
                         activeMenuOption == 3 ? 255 : 90);
    CCFG::getText().draw(renderer,
                         CCFG::getKeyString(CCFG::keyIDSpace),
                         185,
                         161,
                         16,
                         activeMenuOption == 4 ? 255 : 90,
                         activeMenuOption == 4 ? 255 : 90,
                         activeMenuOption == 4 ? 255 : 90);
    CCFG::getText().draw(renderer,
                         CCFG::getKeyString(CCFG::keyIDShift),
                         185,
                         185,
                         16,
                         activeMenuOption == 5 ? 255 : 90,
                         activeMenuOption == 5 ? 255 : 90,
                         activeMenuOption == 5 ? 255 : 90);

    CCFG::getText().draw(renderer,
                         CCFG::canMoveBackward ? "TRUE" : "FALSE",
                         357,
                         209,
                         16,
                         activeMenuOption == 6 ? 255 : 90,
                         activeMenuOption == 6 ? 255 : 90,
                         activeMenuOption == 6 ? 255 : 90);

    if (inSetKey)
    {
        SDL_SetRenderDrawColor(&renderer, 20, 20, 20, 245);
        SDL_RenderFillRect(&renderer, &setKeyRect);
        SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
        setKeyRect.x += 1;
        setKeyRect.y += 1;
        setKeyRect.h -= 2;
        setKeyRect.w -= 2;
        SDL_RenderDrawRect(&renderer, &setKeyRect);
        setKeyRect.x -= 1;
        setKeyRect.y -= 1;
        setKeyRect.h += 2;
        setKeyRect.w += 2;

        CCFG::getText().draw(renderer,
                             "PRESS KEY FOR " + mo[activeMenuOption]->getText(),
                             92,
                             setKeyRect.y + 16,
                             16,
                             255,
                             255,
                             255);
        CCFG::getText().draw(renderer,
                             "PRESS ESC TO CANCEL",
                             92,
                             setKeyRect.y + 40,
                             16,
                             255,
                             255,
                             255);
    }

    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_NONE);
    CCore::getMap().setBackgroundColor(renderer);
}

/* ******************************************** */

void OptionsMenu::enter()
{
    switch (activeMenuOption)
    {
        case 0:
            CCFG::getMusic().playChunk(CCFG::getMusic().cCOIN);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            inSetKey = true;
            break;
        case 6:
            CCFG::canMoveBackward = !CCFG::canMoveBackward;
            break;
        case 7:
            CCore::getMap().resetGameData();
            CCFG::getMM().setViewID(CCFG::getMM().eMainMenu);
            break;
    }
}

void OptionsMenu::escape()
{
    if (inSetKey)
    {
        resetSetKey = true;
    }
    else
    {
        if (escapeToMainMenu)
        {
            CCore::getMap().resetGameData();
            CCFG::getMM().setViewID(CCFG::getMM().eMainMenu);
        }
        else
        {
            CCFG::getMM().setViewID(CCFG::getMM().ePasue);
        }
    }
}

void OptionsMenu::setKey(int keyID)
{
    if (inSetKey && keyID != SDLK_KP_ENTER && keyID != SDLK_RETURN
        && keyID != SDLK_ESCAPE)
    {
        switch (activeMenuOption)
        {
            case 1:
                CCFG::keyIDA = keyID;
                if (CCFG::keyIDD == keyID)
                    CCFG::keyIDD = 0;
                if (CCFG::keyIDS == keyID)
                    CCFG::keyIDS = 0;
                if (CCFG::keyIDSpace == keyID)
                    CCFG::keyIDSpace = 0;
                if (CCFG::keyIDShift == keyID)
                    CCFG::keyIDShift = 0;
                break;
            case 2:
                CCFG::keyIDS = keyID;
                if (CCFG::keyIDA == keyID)
                    CCFG::keyIDA = 0;
                if (CCFG::keyIDD == keyID)
                    CCFG::keyIDD = 0;
                if (CCFG::keyIDSpace == keyID)
                    CCFG::keyIDSpace = 0;
                if (CCFG::keyIDShift == keyID)
                    CCFG::keyIDShift = 0;
                break;
            case 3:
                CCFG::keyIDD = keyID;
                if (CCFG::keyIDA == keyID)
                    CCFG::keyIDA = 0;
                if (CCFG::keyIDS == keyID)
                    CCFG::keyIDS = 0;
                if (CCFG::keyIDSpace == keyID)
                    CCFG::keyIDSpace = 0;
                if (CCFG::keyIDShift == keyID)
                    CCFG::keyIDShift = 0;
                break;
            case 4:
                CCFG::keyIDSpace = keyID;
                if (CCFG::keyIDA == keyID)
                    CCFG::keyIDA = 0;
                if (CCFG::keyIDS == keyID)
                    CCFG::keyIDS = 0;
                if (CCFG::keyIDD == keyID)
                    CCFG::keyIDD = 0;
                if (CCFG::keyIDShift == keyID)
                    CCFG::keyIDShift = 0;
                break;
            case 5:
                CCFG::keyIDShift = keyID;
                if (CCFG::keyIDA == keyID)
                    CCFG::keyIDA = 0;
                if (CCFG::keyIDS == keyID)
                    CCFG::keyIDS = 0;
                if (CCFG::keyIDD == keyID)
                    CCFG::keyIDD = 0;
                if (CCFG::keyIDSpace == keyID)
                    CCFG::keyIDSpace = 0;
                break;
        }
        resetSetKey = true;
    }
    else if (keyID == SDLK_ESCAPE)
    {
        resetSetKey = true;
    }
}

void OptionsMenu::updateActiveButton(int dir)
{
    if (activeMenuOption == 0 && (dir == 1 || dir == 3))
    {
        switch (dir)
        {
            case 1:
                if (CCFG::getMusic().getVolume() < 100)
                {
                    CCFG::getMusic().setVolume(CCFG::getMusic().getVolume() + 5);
                }
                else
                {
                    CCFG::getMusic().setVolume(100);
                }
                break;
            case 3:
                if (CCFG::getMusic().getVolume() > 0)
                {
                    CCFG::getMusic().setVolume(CCFG::getMusic().getVolume() - 5);
                }
                else
                {
                    CCFG::getMusic().setVolume(0);
                }
                break;
        }
        updateVolumeRect();
        CCFG::getMusic().playChunk(CCFG::getMusic().cCOIN);
    }
    if (!inSetKey)
    {
        Menu::updateActiveButton(dir);
    }
}

/* ******************************************** */

void OptionsMenu::updateVolumeRect()
{
    volume.w = CCFG::getMusic().getVolume() * 2;
}

void OptionsMenu::setEscapeToMainMenu(bool escapeToMainMenuToUse)
{
    escapeToMainMenu = escapeToMainMenuToUse;
}