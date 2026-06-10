#include "Vine.h"
#include "Core.h"

/* ******************************************** */

Vine::Vine(int xPos, int yPos, int minionStateToUse, int blockIDToUse)
{
    xPos = (float) xPos * 32 + 4;
    yPos = (float) (CCFG::GAME_HEIGHT - 16 - yPos * 32);

    x = xPos;
    y = yPos;

    minionState = minionStateToUse;
    blockID = blockIDToUse;

    moveSpeed = 0;

    collisionOnlyWithPlayer = true;

    jumpDistance = 0;
    minionSpawned = true;

    hitBoxX = 24;
    hitBoxY = -32;
}

/* ******************************************** */

void Vine::Update()
{
    if (minionState == 0)
    {
        if (CCFG::GAME_HEIGHT + 16 - y * 32 >= jumpDistance)
        {
            jumpDistance += 2;
            hitBoxY += 2;
            yPos -= 2;
        }
    }
    else
    {
        if (jumpDistance < 256)
        {
            jumpDistance += 2;
            hitBoxY += 2;
            yPos -= 2;
        }
    }
}

void Vine::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (jumpDistance < 32)
    {
        CCore::getMap()
            .getMinionBlock(blockID - 1)
            ->Draw(renderer,
                   (int) (x * 32 + CCore::getMap().getXPos()),
                   (int) (CCFG::GAME_HEIGHT - 16 - y * 32 - jumpDistance));
    }
    else
    {
        CCore::getMap()
            .getMinionBlock(blockID - 1)
            ->Draw(renderer,
                   (int) (x * 32 + CCore::getMap().getXPos()),
                   (int) (CCFG::GAME_HEIGHT - 16 - y * 32 - jumpDistance));
        for (int i = 0; i < jumpDistance / 32 - 1; i++)
        {
            img->Draw(
                renderer,
                (int) (x * 32 + CCore::getMap().getXPos()),
                (int) (CCFG::GAME_HEIGHT + 16 - y * 32 + i * 32 - jumpDistance),
                false);
        }
    }
    CCore::getMap()
        .getBlock(CCore::getMap().getMapBlock((int) x, (int) y)->getBlockID())
        ->getSprite()
        ->getTexture()
        ->Draw(renderer,
               (int) (x * 32 + CCore::getMap().getXPos()),
               (int) (CCFG::GAME_HEIGHT - y * 32 - 16
                      - CCore::getMap().getMapBlock((int) x, (int) y)->getYPos()));
}

void Vine::minionPhysics() {}

/* ******************************************** */

void Vine::collisionWithPlayer(bool TOP)
{
    if (minionState == 0)
    {
        CCore::getMap().setInEvent(true);

        CCore::getMap().getEvent().resetData();
        CCore::getMap().getPlayer().resetJump();
        CCore::getMap().getPlayer().stopMove();

        CCore::getMap().getEvent().eventTypeID = CCore::getMap().getEvent().eNormal;

        CCore::getMap().getEvent().speed = 2;

        CCore::getMap().getEvent().newLevelType = CCore::getMap().getLevelType();
        CCore::getMap().getEvent().newCurrentLevel =
            CCore::getMap().getCurrentLevelID();
        CCore::getMap().getEvent().newMoveMap = true;
        CCore::getMap().getEvent().delay = 0;
        CCore::getMap().getEvent().inEvent = false;

        CCore::getMap().getEvent().newMoveMap = true;
        CCore::getMap().getEvent().newUnderWater = false;

        if (xPos + hitBoxX / 2
            > CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos())
        {
            CCore::getMap().getEvent().oldDir.push_back(
                CCore::getMap().getEvent().eRIGHT);
            CCore::getMap().getEvent().oldLength.push_back(
                CCore::getMap().getPlayer().getHitBoxX() - 4);
        }
        else
        {
            CCore::getMap().getEvent().oldDir.push_back(
                CCore::getMap().getEvent().eLEFT);
            CCore::getMap().getEvent().oldLength.push_back(
                CCore::getMap().getPlayer().getHitBoxX() - 4);
        }

        for (int i = 0; i < CCore::getMap().getPlayer().getYPos()
                                + CCore::getMap().getPlayer().getHitBoxY();
             i += 32)
        {
            CCore::getMap().getEvent().oldDir.push_back(
                CCore::getMap().getEvent().eVINE1);
            CCore::getMap().getEvent().oldLength.push_back(16);
            CCore::getMap().getEvent().oldDir.push_back(
                CCore::getMap().getEvent().eVINE2);
            CCore::getMap().getEvent().oldLength.push_back(16);
        }

        switch (CCore::getMap().getCurrentLevelID())
        {
            case 4:
            {
                CCore::getMap().getEvent().newMapXPos = -270 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    CCFG::GAME_HEIGHT - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().oldDir.push_back(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.push_back(274);

                break;
            }
            case 8:
            {
                CCore::getMap().getEvent().newMapXPos = -270 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    CCFG::GAME_HEIGHT - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().oldDir.push_back(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.push_back(274);

                break;
            }
            case 13:
            {
                CCore::getMap().getEvent().newMapXPos = -310 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    CCFG::GAME_HEIGHT - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 0;

                CCore::getMap().getEvent().oldDir.push_back(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.push_back(314);
                break;
            }
            case 17:
            {
                CCore::getMap().getEvent().newMapXPos = -325 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    CCFG::GAME_HEIGHT - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 0;

                CCore::getMap().getEvent().oldDir.push_back(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.push_back(329);
                break;
            }
            case 21:
            {
                CCore::getMap().getEvent().newMapXPos = -390 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    CCFG::GAME_HEIGHT - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 4;

                CCore::getMap().getEvent().oldDir.push_back(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.push_back(394);
                break;
            }
        }

        CCore::getMap().getEvent().oldDir.push_back(
            CCore::getMap().getEvent().eNOTHING);
        CCore::getMap().getEvent().oldLength.push_back(60);

        for (int i = 0; i < 64; i += 32)
        {
            CCore::getMap().getEvent().newDir.push_back(
                CCore::getMap().getEvent().eVINE1);
            CCore::getMap().getEvent().newLength.push_back(16);
            CCore::getMap().getEvent().newDir.push_back(
                CCore::getMap().getEvent().eVINE2);
            CCore::getMap().getEvent().newLength.push_back(16);
        }
    }
    else
    {
    }
}