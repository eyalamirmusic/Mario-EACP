#include "LevelEditor.h"
#include "CFG.h"
#include "Core.h"
#include "Renderer.h"

void LevelEditor::update()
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

void LevelEditor::draw(SDL_Renderer& renderer)
{
    CIMG* texture =
        CCore::getMap().getBlock(currentBlockID)->getSprite()->getTexture();

    auto r = Renderer {renderer};

    if (CCore::mouseRightPressed)
    {
        drawStruct(renderer);

        r.fillRect(drag, {242, 242, 242, 78});
        r.drawRect(drag, {255, 255, 255, 235});
    }
    else
    {
        texture->draw(renderer, block.x, block.y, {255, 255, 255, 225});
        r.drawRect(block, {255, 255, 255, 128});
    }
}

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

void LevelEditor::drawStruct(SDL_Renderer& renderer)
{
    int W = CCore::mouseX - CCore::mouseX % 32 - drag.x + drag.x % 32;
    int H = CCore::mouseY - (CCore::mouseY - 16) % 32 - drag.y + drag.y % 32;
    W += W > 0 ? 32 : 0;
    H += H > 0 ? 32 : -32;

    CIMG* texture =
        CCore::getMap().getBlock(currentBlockID)->getSprite()->getTexture();

    for (int i = 0, k = 0; k < (W > 0 ? W : -W); k += 32, i += W > 0 ? 32 : -32)
    {
        for (int j = 0, m = 0; m < (H > 0 ? H : -H); m += 32, j += H > 0 ? 32 : -32)
        {
            texture->draw(renderer, block.x + i, block.y + j, {255, 255, 255, 225});
        }
    }
}