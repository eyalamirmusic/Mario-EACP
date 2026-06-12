#include "BulletBill.h"
#include "Core.h"
#include "Grid.h"

BulletBill::BulletBill(PointF posToUse, bool, int minionStateToUse)
{
    auto& music = Game::getMusic();
    pos = posToUse.translated(0, -2);

    moveDirection = CCore::getMap().getPlayer().getPos().x
                        - CCore::getMap().getPos().x
                        + (float)CCore::getMap().getPlayer().getHitBoxX() / Grid::TileSize
                    < pos.x + (float)(hitBoxX / Grid::TileSize);
    moveSpeed = 4;

    hitBoxY = 30;

    collisionOnlyWithPlayer = true;

    blockID = CCore::getMap().getCurrentLevelID() == 22 ? 60 : 59;

    minionSpawned = true;

    minionState = minionStateToUse;

    currentJumpSpeed = (float) CCore::getMap().getBlockIDX((int) (pos.x + Grid::HalfTile));
    currentFallingSpeed = (float) CCore::getMap().getBlockIDY((int) (pos.y));

    currentJumpDistance =
        (float) (CCore::getMap().getCurrentLevelID() == 17 ? 73 * Grid::TileSize
                                                           : 0); // -- MIN X
    maxX = CCore::getMap().getCurrentLevelID() == 17
               ? 303 * Grid::TileSize
               : CCore::getMap().getMapWidth() * Grid::TileSize; // -- MAX X

    music.playChunk(Music::eChunk::cBULLETBILL);
}

void BulletBill::update()
{
    if (minionState != -2)
    {
        pos.x += moveDirection ? (float)-moveSpeed : (float)moveSpeed;

        if (pos.x + (float)hitBoxX < currentJumpDistance || pos.x > (float)maxX)
        {
            minionState = -1;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void BulletBill::draw(Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer, screenX(), (int) pos.y + 2, moveDirection);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) pos.y);
    }

    if (minionState == 0)
        CCore::getMap().getBlock(145)->getSprite()->getTexture()->draw(
            renderer,
            (int) (currentJumpSpeed * Grid::TileSize + CCore::getMap().getPos().x),
            (int) ((float)Game::getGameState().gameHeight - Grid::HalfTile - currentFallingSpeed * Grid::TileSize)
                + Grid::TileSize);
}

void BulletBill::minionPhysics() {}

void BulletBill::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void BulletBill::stomped()
{
    setMinionState(-2);
}