#include "Vine.h"
#include "Core.h"
#include "Grid.h"

Vine::Vine(PointF posToUse, int minionStateToUse, int blockIDToUse)
{
    pos = {posToUse.x * Grid::TileSize + 4,
           (float)Game::getGameState().gameHeight - Grid::HalfTile - posToUse.y * Grid::TileSize};

    x = (int) posToUse.x;
    y = (int) posToUse.y;

    minionState = minionStateToUse;
    blockID = blockIDToUse;

    moveSpeed = 0;

    collisionOnlyWithPlayer = true;

    jumpDistance = 0;
    minionSpawned = true;

    hitBoxX = 24;
    hitBoxY = -Grid::TileSize;
}

void Vine::update()
{
    if (minionState == 0)
    {
        if ((float)(Game::getGameState().gameHeight + Grid::HalfTile - y * Grid::TileSize) >= jumpDistance)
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
    if (jumpDistance < Grid::TileSize)
    {
        CCore::getMap()
            .getMinionBlock(blockID - 1)
            ->draw(renderer,
                   (int) ((float)x * Grid::TileSize + CCore::getMap().getPos().x),
                   (int) ((float)(state.gameHeight - Grid::HalfTile - y * Grid::TileSize) - jumpDistance));
    }
    else
    {
        CCore::getMap()
            .getMinionBlock(blockID - 1)
            ->draw(renderer,
                   (int) ((float)x * Grid::TileSize + CCore::getMap().getPos().x),
                   (int) ((float)(state.gameHeight - Grid::HalfTile - y * Grid::TileSize) - jumpDistance));
        for (int i = 0; (float)i < jumpDistance / Grid::TileSize - 1; i++)
        {
            img->draw(renderer,
                      (int) ((float)x * Grid::TileSize + CCore::getMap().getPos().x),
                      (int) ((float)(Game::getGameState().gameHeight + Grid::HalfTile - y * Grid::TileSize + i * Grid::TileSize)
                             - jumpDistance),
                      false);
        }
    }
    CCore::getMap()
        .getBlock(CCore::getMap().getMapBlock((int) x, (int) y)->getBlockID())
        ->getSprite()
        ->getTexture()
        ->draw(renderer,
               (int) ((float)x * Grid::TileSize + CCore::getMap().getPos().x),
               (int) (state.gameHeight - y * Grid::TileSize - Grid::HalfTile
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

        CCore::getMap().getEvent().eventTypeID = Event::eventType::eNormal;

        CCore::getMap().getEvent().speed = 2;

        CCore::getMap().getEvent().newLevelType = CCore::getMap().getLevelType();
        CCore::getMap().getEvent().newCurrentLevel =
            CCore::getMap().getCurrentLevelID();
        CCore::getMap().getEvent().newMoveMap = true;
        CCore::getMap().getEvent().delay = 0;
        CCore::getMap().getEvent().inEvent = false;

        CCore::getMap().getEvent().newMoveMap = true;
        CCore::getMap().getEvent().newUnderWater = false;

        if (pos.x + (float)(hitBoxX / 2)
            > CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x)
        {
            CCore::getMap().getEvent().oldDir.add(Event::animationType::eRIGHT);
            CCore::getMap().getEvent().oldLength.add(
                CCore::getMap().getPlayer().getHitBoxX() - 4);
        }
        else
        {
            CCore::getMap().getEvent().oldDir.add(Event::animationType::eLEFT);
            CCore::getMap().getEvent().oldLength.add(
                CCore::getMap().getPlayer().getHitBoxX() - 4);
        }

        for (int i = 0; (float)i < CCore::getMap().getPlayer().getPos().y
                                + (float)CCore::getMap().getPlayer().getHitBoxY();
             i += Grid::TileSize)
        {
            CCore::getMap().getEvent().oldDir.add(Event::animationType::eVINE1);
            CCore::getMap().getEvent().oldLength.add(16);
            CCore::getMap().getEvent().oldDir.add(Event::animationType::eVINE2);
            CCore::getMap().getEvent().oldLength.add(16);
        }

        switch (CCore::getMap().getCurrentLevelID())
        {
            case 4:
            {
                CCore::getMap().getEvent().newMapXPos = -270 * Grid::TileSize;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().oldDir.add(
                    Event::animationType::eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(274);

                break;
            }
            case 8:
            {
                CCore::getMap().getEvent().newMapXPos = -270 * Grid::TileSize;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().oldDir.add(
                    Event::animationType::eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(274);

                break;
            }
            case 13:
            {
                CCore::getMap().getEvent().newMapXPos = -310 * Grid::TileSize;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 0;

                CCore::getMap().getEvent().oldDir.add(
                    Event::animationType::eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(314);
                break;
            }
            case 17:
            {
                CCore::getMap().getEvent().newMapXPos = -325 * Grid::TileSize;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 0;

                CCore::getMap().getEvent().oldDir.add(
                    Event::animationType::eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(329);
                break;
            }
            case 21:
            {
                CCore::getMap().getEvent().newMapXPos = -390 * Grid::TileSize;
                CCore::getMap().getEvent().newPlayerXPos = 128;
                CCore::getMap().getEvent().newPlayerYPos =
                    state.gameHeight - CCore::getMap().getPlayer().getHitBoxY();
                CCore::getMap().getEvent().newLevelType = 4;

                CCore::getMap().getEvent().oldDir.add(
                    Event::animationType::eVINESPAWN);
                CCore::getMap().getEvent().oldLength.add(394);
                break;
            }
        }

        CCore::getMap().getEvent().oldDir.add(Event::animationType::eNOTHING);
        CCore::getMap().getEvent().oldLength.add(60);

        for (int i = 0; i < 64; i += Grid::TileSize)
        {
            CCore::getMap().getEvent().newDir.add(Event::animationType::eVINE1);
            CCore::getMap().getEvent().newLength.add(16);
            CCore::getMap().getEvent().newDir.add(Event::animationType::eVINE2);
            CCore::getMap().getEvent().newLength.add(16);
        }
    }
    else
    {
    }
}