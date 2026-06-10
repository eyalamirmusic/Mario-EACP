#include "Pipe.h"
#include "Core.h"

/* ******************************************** */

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
    type = typeToUse;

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

/* ******************************************** */

void Pipe::checkUse()
{
    if (type == 0 || type == 2)
    {
        if (CCore::getMap().getPlayer().getSquat()
            && -(int) CCore::getMap().getXPos()
                       + CCore::getMap().getPlayer().getXPos()
                   >= lx * 32 + 4
            && -(int) CCore::getMap().getXPos()
                       + CCore::getMap().getPlayer().getXPos()
                       + CCore::getMap().getPlayer().getHitBoxX()
                   < (rx + 1) * 32 - 4)
        {
            setEvent();
        }
    }
    else
    {
        if (!CCore::getMap().getPlayer().getSquat()
            && CCore::getMap().getBlockIDX(
                   -(int) CCore::getMap().getXPos()
                   + CCore::getMap().getPlayer().getXPos()
                   + CCore::getMap().getPlayer().getHitBoxX() / 2 + 2)
                   == rx - 1
            && CCore::getMap().getBlockIDY(CCore::getMap().getPlayer().getYPos()
                                           + CCore::getMap().getPlayer().getHitBoxY()
                                           + 2)
                   == ry - 1)
        {
            setEvent();
        }
    }
}

/* ******************************************** */

void Pipe::setEvent()
{
    CCore::getMap().getEvent().resetData();
    CCore::getMap().getPlayer().stopMove();
    CCore::getMap().getPlayer().resetJump();

    CCFG::getMusic().playChunk(CCFG::getMusic().cPIPE);

    CCore::getMap().getEvent().eventTypeID = CCore::getMap().getEvent().eNormal;

    CCore::getMap().getEvent().newCurrentLevel = newCurrentLevel;
    CCore::getMap().getEvent().newLevelType = newLevelType;
    CCore::getMap().getEvent().newMoveMap = newMoveMap;

    CCore::getMap().getEvent().speed = speed;
    CCore::getMap().getEvent().delay = delay;

    CCore::getMap().getEvent().inEvent = false;

    CCore::getMap().getEvent().newUnderWater = newUnderWater;

    CCore::getMap().getEvent().newMapXPos =
        (newPlayerPosX <= 32 * 2 ? 0 : -(newPlayerPosX - 32 * 2));
    CCore::getMap().getEvent().newPlayerXPos =
        (newPlayerPosX <= 32 * 2 ? newPlayerPosX : 32 * 2);
    CCore::getMap().getEvent().newPlayerYPos = newPlayerPosY;

    if (type == 0)
    { // VERTICAL -> NONE
        CCore::getMap().getEvent().newPlayerYPos -=
            CCore::getMap().getPlayer().getPowerLVL() > 0 ? 32 : 0;
        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eBOT);
        CCore::getMap().getEvent().oldLength.add(
            CCore::getMap().getPlayer().getHitBoxY());

        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eNOTHING);
        CCore::getMap().getEvent().oldLength.add(35);

        for (int i = 0; i < 3; i++)
        {
            CCore::getMap().getEvent().reDrawX.add(lx);
            CCore::getMap().getEvent().reDrawY.add(ly - i);
            CCore::getMap().getEvent().reDrawX.add(rx);
            CCore::getMap().getEvent().reDrawY.add(ry - i);
        }
    }
    else if (type == 1)
    {
        CCore::getMap().getEvent().newPlayerXPos +=
            32 - CCore::getMap().getPlayer().getHitBoxX() / 2;

        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eRIGHT);
        CCore::getMap().getEvent().oldLength.add(
            CCore::getMap().getPlayer().getHitBoxX());

        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eNOTHING);
        CCore::getMap().getEvent().oldLength.add(35);

        CCore::getMap().getEvent().newDir.add(
            CCore::getMap().getEvent().ePLAYPIPETOP);
        CCore::getMap().getEvent().newLength.add(1);

        CCore::getMap().getEvent().newDir.add(CCore::getMap().getEvent().eNOTHING);
        CCore::getMap().getEvent().newLength.add(35);

        CCore::getMap().getEvent().newDir.add(CCore::getMap().getEvent().eTOP);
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
        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eBOT);
        CCore::getMap().getEvent().oldLength.add(
            CCore::getMap().getPlayer().getHitBoxY());

        CCore::getMap().getEvent().oldDir.add(CCore::getMap().getEvent().eNOTHING);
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
            CCore::getMap().getEvent().ePLAYPIPETOP);
        CCore::getMap().getEvent().newLength.add(1);

        CCore::getMap().getEvent().newDir.add(CCore::getMap().getEvent().eNOTHING);
        CCore::getMap().getEvent().newLength.add(35);

        CCore::getMap().getEvent().newDir.add(CCore::getMap().getEvent().eTOP);
        CCore::getMap().getEvent().newLength.add(
            CCore::getMap().getPlayer().getHitBoxY());
    }

    CCore::getMap().setInEvent(true);
}