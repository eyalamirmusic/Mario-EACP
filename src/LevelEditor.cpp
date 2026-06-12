#include "LevelEditor.h"
#include "CFG.h"
#include "Core.h"
#include "Renderer.h"
#include "Grid.h"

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
            CCore::mouseX - (-(int) CCore::getMap().getPos().x + CCore::mouseX) % Grid::TileSize;
        block.y = CCore::mouseY - (CCore::mouseY - Grid::HalfTile) % Grid::TileSize;
        block.w = block.h = Grid::TileSize;

        drag.x = CCore::mouseX;
        drag.y = CCore::mouseY;
    }

    editMap();
}

void LevelEditor::draw(Renderer& renderer)
{
    CIMG* texture =
        CCore::getMap().getBlock(currentBlockID)->getSprite()->getTexture();

    if (CCore::mouseRightPressed)
    {
        drawStruct(renderer);

        renderer.fillRect(drag, {242, 242, 242, 78});
        renderer.drawRect(drag, {255, 255, 255, 235});
    }
    else
    {
        texture->draw(renderer, block.x, block.y, {255, 255, 255, 225});
        renderer.drawRect(block, {255, 255, 255, 128});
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
                (int) (((-CCore::getMap().getPos().x + (float)CCore::mouseX)
                        - (float)((int) ((-CCore::getMap().getPos().x + (float)CCore::mouseX)) % Grid::TileSize))
                       / Grid::TileSize),
                (Game::getGameState().gameHeight - CCore::mouseY + Grid::HalfTile) / Grid::TileSize)
            ->setBlockID(currentBlockID);
    }
}

void LevelEditor::drawStruct(Renderer& renderer)
{
    int W = CCore::mouseX - CCore::mouseX % Grid::TileSize - drag.x + drag.x % Grid::TileSize;
    int H = CCore::mouseY - (CCore::mouseY - Grid::HalfTile) % Grid::TileSize - drag.y + drag.y % Grid::TileSize;
    W += W > 0 ? 32 : 0;
    H += H > 0 ? 32 : -Grid::TileSize;

    CIMG* texture =
        CCore::getMap().getBlock(currentBlockID)->getSprite()->getTexture();

    for (int i = 0, k = 0; k < (W > 0 ? W : -W); k += Grid::TileSize, i += W > 0 ? 32 : -Grid::TileSize)
    {
        for (int j = 0, m = 0; m < (H > 0 ? H : -H); m += Grid::TileSize, j += H > 0 ? 32 : -Grid::TileSize)
        {
            texture->draw(renderer, block.x + i, block.y + j, {255, 255, 255, 225});
        }
    }
}