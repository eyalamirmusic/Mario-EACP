#include "BulletBill.h"
#include "Core.h"

/* ******************************************** */

BulletBill::BulletBill(int iXPos,
                       int iYPos,
                       bool moveDirectionToUse,
                       int minionStateToUse)
{
    fXPos = (float) iXPos;
    fYPos = (float) iYPos - 2;

    moveDirection = CCore::getMap()->getPlayer()->getXPos()
                        - CCore::getMap()->getXPos()
                        + CCore::getMap()->getPlayer()->getHitBoxX() / 32
                    < fXPos + iHitBoxX / 32;
    moveSpeed = 4;

    iHitBoxY = 30;

    collisionOnlyWithPlayer = true;

    iBlockID = CCore::getMap()->getCurrentLevelID() == 22 ? 60 : 59;

    minionSpawned = true;

    minionState = minionStateToUse;

    currentJumpSpeed = (float) CCore::getMap()->getBlockIDX((int) (fXPos + 16));
    currentFallingSpeed = (float) CCore::getMap()->getBlockIDY((int) (fYPos));

    currentJumpDistance =
        (float) (CCore::getMap()->getCurrentLevelID() == 17 ? 73 * 32
                                                            : 0); // -- MIN X
    jumpState = CCore::getMap()->getCurrentLevelID() == 17
                    ? 303 * 32
                    : CCore::getMap()->getMapWidth() * 32; // -- MAX X

    CCFG::getMusic()->PlayChunk(CCFG::getMusic()->cBULLETBILL);
}

BulletBill::~BulletBill() {}

/* ******************************************** */

void BulletBill::Update()
{
    if (minionState != -2)
    {
        fXPos += moveDirection ? -moveSpeed : moveSpeed;

        if (fXPos + iHitBoxX < currentJumpDistance || fXPos > jumpState)
        {
            minionState = -1;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void BulletBill::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    if (minionState != -2)
    {
        iIMG->Draw(rR,
                   (int) fXPos + (int) CCore::getMap()->getXPos(),
                   (int) fYPos + 2,
                   moveDirection);
    }
    else
    {
        iIMG->DrawVert(
            rR, (int) fXPos + (int) CCore::getMap()->getXPos(), (int) fYPos);
    }

    if (minionState == 0)
        CCore::getMap()->getBlock(145)->getSprite()->getTexture()->Draw(
            rR,
            (int) (currentJumpSpeed * 32 + CCore::getMap()->getXPos()),
            (int) (CCFG::GAME_HEIGHT - 16 - currentFallingSpeed * 32) + 32);
}

void BulletBill::minionPhysics() {}

/* ******************************************** */

void BulletBill::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap()->getPlayer()->getStarEffect() || TOP)
    {
        setMinionState(-2);
    }
    else
    {
        CCore::getMap()->playerDeath(true, false);
    }
}