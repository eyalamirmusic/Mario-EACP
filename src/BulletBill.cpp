#include "BulletBill.h"
#include "Core.h"

BulletBill::BulletBill(int x, int y, bool, int minionStateToUse)
{
    auto& music = Game::getMusic();
    pos.x = (float) x;
    pos.y = (float) y - 2;

    moveDirection = CCore::getMap().getPlayer().getPos().x
                        - CCore::getMap().getPos().x
                        + CCore::getMap().getPlayer().getHitBoxX() / 32
                    < pos.x + hitBoxX / 32;
    moveSpeed = 4;

    hitBoxY = 30;

    collisionOnlyWithPlayer = true;

    blockID = CCore::getMap().getCurrentLevelID() == 22 ? 60 : 59;

    minionSpawned = true;

    minionState = minionStateToUse;

    currentJumpSpeed = (float) CCore::getMap().getBlockIDX((int) (pos.x + 16));
    currentFallingSpeed = (float) CCore::getMap().getBlockIDY((int) (pos.y));

    currentJumpDistance =
        (float) (CCore::getMap().getCurrentLevelID() == 17 ? 73 * 32
                                                           : 0); // -- MIN X
    jumpState = CCore::getMap().getCurrentLevelID() == 17
                    ? 303 * 32
                    : CCore::getMap().getMapWidth() * 32; // -- MAX X

    music.playChunk(music.cBULLETBILL);
}

void BulletBill::update()
{
    if (minionState != -2)
    {
        pos.x += moveDirection ? -moveSpeed : moveSpeed;

        if (pos.x + hitBoxX < currentJumpDistance || pos.x > jumpState)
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
            (int) (currentJumpSpeed * 32 + CCore::getMap().getPos().x),
            (int) (Game::getGameState().gameHeight - 16 - currentFallingSpeed * 32)
                + 32);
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