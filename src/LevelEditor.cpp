#include "LevelEditor.h"
#include "CFG.h"
#include "Core.h"

/* ******************************************** */

void LevelEditor::Update()
{
    if (CCore::mouseRightPressed)
    {
        drag.w = CCore::mouseX - drag.x;
        drag.h = CCore::mouseY - drag.y;
    }
    else
    {
        block.x =
            CCore::mouseX - (-(int) CCore::getMap().getXPos() + CCore::mouseX) % 32;
        block.y = CCore::mouseY - (CCore::mouseY - 16) % 32;
        block.w = block.h = 32;

        drag.x = CCore::mouseX;
        drag.y = CCore::mouseY;
    }

    editMap();
}

void LevelEditor::Draw(SDL_Renderer& renderer)
{
    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 128);
    SDL_SetTextureAlphaMod(CCore::getMap()
                               .getBlock(currentBlockID)
                               ->getSprite()
                               ->getTexture()
                               ->getIMG(),
                           225);

    if (CCore::mouseRightPressed)
    {
        drawStruct(renderer);

        SDL_SetRenderDrawColor(&renderer, 242, 242, 242, 78);
        SDL_RenderFillRect(&renderer, &drag);
        SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 235);
        SDL_RenderDrawRect(&renderer, &drag);
    }
    else
    {
        CCore::getMap()
            .getBlock(currentBlockID)
            ->getSprite()
            ->getTexture()
            ->Draw(renderer, block.x, block.y);
        SDL_RenderDrawRect(&renderer, &block);
    }

    SDL_SetTextureAlphaMod(CCore::getMap()
                               .getBlock(currentBlockID)
                               ->getSprite()
                               ->getTexture()
                               ->getIMG(),
                           255);
    SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);
    SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_NONE);
}

/* ******************************************** */

void LevelEditor::mouseWheel(int Y)
{
    if (Y > 0)
    {
        if (currentBlockID > 0)
        {
            currentBlockID -= Y;
        }
    }
    else
    {
        if (currentBlockID < 100)
        {
            currentBlockID -= Y;
        }
    }
}

void LevelEditor::editMap()
{
    if (CCore::mouseLeftPressed)
    {
        CCore::getMap()
            .getMapBlock(
                (int) (((-CCore::getMap().getXPos() + CCore::mouseX)
                        - (int) ((-CCore::getMap().getXPos() + CCore::mouseX)) % 32)
                       / 32),
                (CCFG::GAME_HEIGHT - CCore::mouseY + 16) / 32)
            ->setBlockID(currentBlockID);
    }
}

/* ******************************************** */

void LevelEditor::drawStruct(SDL_Renderer& renderer)
{
    int W = CCore::mouseX - CCore::mouseX % 32 - drag.x + drag.x % 32;
    int H = CCore::mouseY - (CCore::mouseY - 16) % 32 - drag.y + drag.y % 32;
    W += W > 0 ? 32 : 0;
    H += H > 0 ? 32 : -32;

    for (int i = 0, k = 0; k < (W > 0 ? W : -W); k += 32, i += W > 0 ? 32 : -32)
    {
        for (int j = 0, m = 0; m < (H > 0 ? H : -H); m += 32, j += H > 0 ? 32 : -32)
        {
            CCore::getMap()
                .getBlock(currentBlockID)
                ->getSprite()
                ->getTexture()
                ->Draw(renderer, block.x + i, block.y + j);
        }
    }
}