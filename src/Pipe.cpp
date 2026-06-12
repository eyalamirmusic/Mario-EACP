#include "Pipe.h"
#include "Core.h"
#include "Grid.h"

Pipe::Pipe(int typeToUse,
           int lxToUse,
           int lyToUse,
           int rxToUse,
           int ryToUse,
           int newPlayerPosXToUse,
           int newPlayerPosYToUse,
           int newCurrentLevelToUse,
           int newLevelTypeToUse,
           bool newMoveMapToUse,
           int delayToUse,
           int speedToUse,
           bool newUnderWaterToUse)
{
    type = static_cast<PipeType>(typeToUse);

    lx = lxToUse;
    ly = lyToUse;
    rx = rxToUse;
    ry = ryToUse;

    newPlayerPosX = newPlayerPosXToUse;
    newPlayerPosY = newPlayerPosYToUse;

    newCurrentLevel = newCurrentLevelToUse;
    newLevelType = newLevelTypeToUse;
    newMoveMap = newMoveMapToUse;
    newUnderWater = newUnderWaterToUse;

    delay = delayToUse;

    speed = speedToUse;
}

void Pipe::checkUse()
{
    if (type == PipeType::Vertical || type == PipeType::VerticalToVertical)
    {
        if (CCore::getMap().getPlayer().getSquat()
            && (float)-(int) CCore::getMap().getPos().x
                       + CCore::getMap().getPlayer().getPos().x
                   >= (float)lx * Grid::TileSize + 4
            && (float)-(int) CCore::getMap().getPos().x
                       + CCore::getMap().getPlayer().getPos().x
                       + (float)CCore::getMap().getPlayer().getHitBoxX()
                   < (float)(rx + 1) * Grid::TileSize - 4)
        {
            setEvent();
        }
    }
    else
    {
        if (!CCore::getMap().getPlayer().getSquat()
            && CCore::getMap().getBlockIDX((int) (
                   (float)-(int) CCore::getMap().getPos().x
                   + CCore::getMap().getPlayer().getPos().x
                   + (float)(CCore::getMap().getPlayer().getHitBoxX() / 2) + 2))
                   == rx - 1
            && CCore::getMap().getBlockIDY((int) (CCore::getMap().getPlayer().getPos().y
                                           + (float)CCore::getMap().getPlayer().getHitBoxY()
                                           + 2))
                   == ry - 1)
        {
            setEvent();
        }
    }
}

void Pipe::setEvent()
{
    auto& music = Game::getMusic();
    CCore::getMap().getEvent().resetData();
    CCore::getMap().getPlayer().stopMove();
    CCore::getMap().getPlayer().resetJump();

    music.playChunk(Music::eChunk::cPIPE);

    CCore::getMap().getEvent().eventTypeID = Event::eventType::eNormal;

    CCore::getMap().getEvent().newCurrentLevel = newCurrentLevel;
    CCore::getMap().getEvent().newLevelType = newLevelType;
    CCore::getMap().getEvent().newMoveMap = newMoveMap;

    CCore::getMap().getEvent().speed = speed;
    CCore::getMap().getEvent().delay = delay;

    CCore::getMap().getEvent().inEvent = false;

    CCore::getMap().getEvent().newUnderWater = newUnderWater;

    CCore::getMap().getEvent().newMapXPos =
        (newPlayerPosX <= Grid::TileSize * 2 ? 0 : -(newPlayerPosX - Grid::TileSize * 2));
    CCore::getMap().getEvent().newPlayerXPos =
        (newPlayerPosX <= Grid::TileSize * 2 ? newPlayerPosX : Grid::TileSize * 2);
    CCore::getMap().getEvent().newPlayerYPos = newPlayerPosY;

    if (type == PipeType::Vertical)
    { // VERTICAL -> NONE
        CCore::getMap().getEvent().newPlayerYPos -=
            CCore::getMap().getPlayer().getPowerLVL() > 0 ? 32 : 0;
        CCore::getMap().getEvent().oldDir.add(Event::animationType::eBOT);
        CCore::getMap().getEvent().oldLength.add(
            CCore::getMap().getPlayer().getHitBoxY());

        CCore::getMap().getEvent().oldDir.add(Event::animationType::eNOTHING);
        CCore::getMap().getEvent().oldLength.add(35);

        for (int i = 0; i < 3; i++)
        {
            CCore::getMap().getEvent().reDrawX.add(lx);
            CCore::getMap().getEvent().reDrawY.add(ly - i);
            CCore::getMap().getEvent().reDrawX.add(rx);
            CCore::getMap().getEvent().reDrawY.add(ry - i);
        }
    }
    else if (type == PipeType::HorizontalToVertical)
    {
        CCore::getMap().getEvent().newPlayerXPos +=
            Grid::TileSize - CCore::getMap().getPlayer().getHitBoxX() / 2;

        CCore::getMap().getEvent().oldDir.add(Event::animationType::eRIGHT);
        CCore::getMap().getEvent().oldLength.add(
            CCore::getMap().getPlayer().getHitBoxX());

        CCore::getMap().getEvent().oldDir.add(Event::animationType::eNOTHING);
        CCore::getMap().getEvent().oldLength.add(35);

        CCore::getMap().getEvent().newDir.add(
            Event::animationType::ePLAYPIPETOP);
        CCore::getMap().getEvent().newLength.add(1);

        CCore::getMap().getEvent().newDir.add(Event::animationType::eNOTHING);
        CCore::getMap().getEvent().newLength.add(35);

        CCore::getMap().getEvent().newDir.add(Event::animationType::eTOP);
        CCore::getMap().getEvent().newLength.add(
            CCore::getMap().getPlayer().getHitBoxY());

        for (int i = 0; i < 3; i++)
        {
            CCore::getMap().getEvent().reDrawX.add(lx + i);
            CCore::getMap().getEvent().reDrawY.add(ly);
            CCore::getMap().getEvent().reDrawX.add(rx + i);
            CCore::getMap().getEvent().reDrawY.add(ry);

            CCore::getMap().getEvent().reDrawX.add(CCore::getMap().getBlockIDX(
                CCore::getMap().getEvent().newPlayerXPos
                - CCore::getMap().getEvent().newMapXPos));
            CCore::getMap().getEvent().reDrawY.add(
                CCore::getMap().getBlockIDY(newPlayerPosY) - 1 - i);
            CCore::getMap().getEvent().reDrawX.add(
                CCore::getMap().getBlockIDX(CCore::getMap().getEvent().newPlayerXPos
                                            - CCore::getMap().getEvent().newMapXPos)
                + 1);
            CCore::getMap().getEvent().reDrawY.add(
                CCore::getMap().getBlockIDY(newPlayerPosY) - 1 - i);
        }
    }
    else
    { // -- VERT -> VERT
        CCore::getMap().getEvent().newPlayerXPos -=
            CCore::getMap().getPlayer().getPowerLVL() > 0
                ? 32
                : 0 - CCore::getMap().getPlayer().getHitBoxX() / 2;
        CCore::getMap().getEvent().oldDir.add(Event::animationType::eBOT);
        CCore::getMap().getEvent().oldLength.add(
            CCore::getMap().getPlayer().getHitBoxY());

        CCore::getMap().getEvent().oldDir.add(Event::animationType::eNOTHING);
        CCore::getMap().getEvent().oldLength.add(55);

        for (int i = 0; i < 3; i++)
        {
            CCore::getMap().getEvent().reDrawX.add(lx);
            CCore::getMap().getEvent().reDrawY.add(ly - i);
            CCore::getMap().getEvent().reDrawX.add(rx);
            CCore::getMap().getEvent().reDrawY.add(ry - i);

            CCore::getMap().getEvent().reDrawX.add(CCore::getMap().getBlockIDX(
                CCore::getMap().getEvent().newPlayerXPos
                - CCore::getMap().getEvent().newMapXPos));
            CCore::getMap().getEvent().reDrawY.add(
                CCore::getMap().getBlockIDY(newPlayerPosY) - 1 - i);
            CCore::getMap().getEvent().reDrawX.add(
                CCore::getMap().getBlockIDX(CCore::getMap().getEvent().newPlayerXPos
                                            - CCore::getMap().getEvent().newMapXPos)
                + 1);
            CCore::getMap().getEvent().reDrawY.add(
                CCore::getMap().getBlockIDY(newPlayerPosY) - 1 - i);
        }

        CCore::getMap().getEvent().newDir.add(
            Event::animationType::ePLAYPIPETOP);
        CCore::getMap().getEvent().newLength.add(1);

        CCore::getMap().getEvent().newDir.add(Event::animationType::eNOTHING);
        CCore::getMap().getEvent().newLength.add(35);

        CCore::getMap().getEvent().newDir.add(Event::animationType::eTOP);
        CCore::getMap().getEvent().newLength.add(
            CCore::getMap().getPlayer().getHitBoxY());
    }

    CCore::getMap().setInEvent(true);
}