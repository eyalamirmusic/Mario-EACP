#pragma once

class Pipe
{
public:
    enum class PipeType
    {
        Vertical = 0,
        HorizontalToVertical = 1,
        VerticalToVertical = 2,
    };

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
    PipeType type;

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
