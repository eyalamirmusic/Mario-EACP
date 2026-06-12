#include "Vine.h"
#include "Core.h"

Vine::Vine(PointF posToUse, int minionStateToUse, int blockIDToUse)
{
    pos = {posToUse.x * 32 + 4,
           Game::getGameState().gameHeight - 16 - posToUse.y * 32};

    x = posToUse.x;
    y = posToUse.y;

    minionState = minionStateToUse;
    blockID = blockIDToUse;

    moveSpeed = 0;

    collisionOnlyWithPlayer = true;

    jumpDistance = 0;
    minionSpawned = true;

    hitBoxX = 24;
    hitBoxY = -32;
}

void Vine::update()
{
    if (minionState == 0)
    {
        if (Game::getGameState().gameHeight + 16 - y * 32 >= jumpDistance)
        {
            jumpDistance += 2;
            hitBoxY += 2;
            pos.y -= 2;
        }
    }
    else
    {
        if (jumpDistance < 256)
        {
            jumpDistance += 2;
            hitBoxY += 2;
            pos.y -= 2;
        }
    }
}

void Vine::draw(Renderer& renderer, CIMG* img)
{
    auto& state = Game::getGameState();
    if (jumpDistance < 32)
    {
        CCore::getMap()
            .getMinionBlock(blockID - 1)
            ->draw(renderer,
                   (int) (x * 32 + CCore::getMap().getPos().x),
                   (int) (state.gameHeight - 16 - y * 32 - jumpDistance));
    }
    else
    {
        CCore::getMap()
            .getMinionBlock(blockID - 1)
            ->draw(renderer,
                   (int) (x * 32 + CCore::getMap().getPos().x),
                   (int) (state.gameHeight - 16 - y * 32 - jumpDistance));
        for (int i = 0; i < jumpDistance / 32 - 1; i++)
        {
            img->draw(renderer,
                      (int) (x * 32 + CCore::getMap().getPos().x),
                      (int) (Game::getGameState().gameHeight + 16 - y * 32 + i * 32
                             - jumpDistance),
                      false);
        }
    }
    CCore::getMap()
        .getBlock(CCore::getMap().getMapBlock((int) x, (int) y)->getBlockID())
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               (int) (x * 32 + CCore::getMap().getPos().x),
               (int) (state.gameHeight - y * 32 - 16
                      - CCore::getMap().getMapBlock((int) x, (int) y)->getYPos()));
}

void Vine::minionPhysics() {}

void Vine::collisionWithPlayer(bool)
{
    auto& state = Game::getGameState();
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

        if (pos.x + hitBoxX / 2
            > CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x)
        {
            CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eRIGHT);
            CCore::getMap().getEvent().oldLength.add(
                CCore::getMap().getPlayer().getHitBoxX() - 4);
        }
        else
        {
            CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eLEFT);
            CCore::getMap().getEvent().oldLength.add(
                CCore::getMap().getPlayer().getHitBoxX() - 4);
        }

        for (int i = 0; i < CCore::getMap().getPlayer().getPos().y
                                + CCore::getMap().getPlayer().getHitBoxY();
             i += 32)
        {
            CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eVINE1);
            CCore::getMap().getEvent().oldLength.add(16);
            CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eVINE2);
            CCore::getMap().getEvent().oldLength.add(16);
        }

        switch (CCore::getMap().getCurrentLevelID())
        {
            case 4:
            {
                CCore::getMap().getEvent().newMapXPos = -270 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().oldDir.add(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(274);

                break;
            }
            case 8:
            {
                CCore::getMap().getEvent().newMapXPos = -270 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().oldDir.add(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(274);

                break;
            }
            case 13:
            {
                CCore::getMap().getEvent().newMapXPos = -310 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 0;

                CCore::getMap().getEvent().oldDir.add(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(314);
                break;
            }
            case 17:
            {
                CCore::getMap().getEvent().newMapXPos = -325 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 0;

                CCore::getMap().getEvent().oldDir.add(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(329);
                break;
            }
            case 21:
            {
                CCore::getMap().getEvent().newMapXPos = -390 * 32;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 4;

                CCore::getMap().getEvent().oldDir.add(
                    CCore::getMap().getEvent().eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(394);
                break;
            }
        }

        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eNOTHING);
        CCore::getMap().getEvent().oldLength.add(60);

        for (int i = 0; i < 64; i += 32)
        {
            CCore::getMap().getEvent().newDir.add(CCore::getMap().getEvent().eVINE1);
            CCore::getMap().getEvent().newLength.add(16);
            CCore::getMap().getEvent().newDir.add(CCore::getMap().getEvent().eVINE2);
            CCore::getMap().getEvent().newLength.add(16);
        }
    }
    else
    {
    }
}