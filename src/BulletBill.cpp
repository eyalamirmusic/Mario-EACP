#include "BulletBill.h"
#include "Core.h"

/* ******************************************** */

BulletBill::BulletBill(int xPos,
                       int yPos,
                       bool moveDirectionToUse,
                       int minionStateToUse)
{
    xPos = (float) xPos;
    yPos = (float) yPos - 2;

    moveDirection = CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                        + CCore::getMap().getPlayer().getHitBoxX() / 32
                    < xPos + hitBoxX / 32;
    moveSpeed = 4;

    hitBoxY = 30;

    collisionOnlyWithPlayer = true;

    blockID = CCore::getMap().getCurrentLevelID() == 22 ? 60 : 59;

    minionSpawned = true;

    minionState = minionStateToUse;

    currentJumpSpeed = (float) CCore::getMap().getBlockIDX((int) (xPos + 16));
    currentFallingSpeed = (float) CCore::getMap().getBlockIDY((int) (yPos));

    currentJumpDistance =
        (float) (CCore::getMap().getCurrentLevelID() == 17 ? 73 * 32
                                                           : 0); // -- MIN X
    jumpState = CCore::getMap().getCurrentLevelID() == 17
                    ? 303 * 32
                    : CCore::getMap().getMapWidth() * 32; // -- MAX X

    CCFG::getMusic().PlayChunk(CCFG::getMusic().cBULLETBILL);
}

/* ******************************************** */

void BulletBill::Update()
{
    if (minionState != -2)
    {
        xPos += moveDirection ? -moveSpeed : moveSpeed;

        if (xPos + hitBoxX < currentJumpDistance || xPos > jumpState)
        {
            minionState = -1;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void BulletBill::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos + 2,
                  moveDirection);
    }
    else
    {
        img->DrawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos);
    }

    if (minionState == 0)
        CCore::getMap().getBlock(145)->getSprite()->getTexture()->Draw(
            renderer,
            (int) (currentJumpSpeed * 32 + CCore::getMap().getXPos()),
            (int) (CCFG::GAME_HEIGHT - 16 - currentFallingSpeed * 32) + 32);
}

void BulletBill::minionPhysics() {}

/* ******************************************** */

void BulletBill::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect() || TOP)
    {
        setMinionState(-2);
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}