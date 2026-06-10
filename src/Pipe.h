#pragma once

class Pipe
{
public:
    Pipe(int typeToUse,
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
         bool newUnderWaterToUse);

    void checkUse();
    void setEvent();

private:
    // ----- 0 = VERTICAL, 1 = HORIZONTAL -> VERTICAL, 2 = VERTICAL -> VERTICAL
    int type;

    // ----- X, Y LEFT Block Position
    int lx, ly;
    // ----- X, Y RIGHT Block Position
    int rx, ry;

    int newPlayerPosX, newPlayerPosY;

    // ----- MAP LVL ID
    int newCurrentLevel;
    int newLevelType;
    bool newMoveMap;
    bool newUnderWater;

    int delay;

    int speed;
};
