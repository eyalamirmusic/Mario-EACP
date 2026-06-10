#pragma once

class Pipe
{
public:
    Pipe(int iTypeToUse,
         int iLXToUse,
         int iLYToUse,
         int iRXToUse,
         int iRYToUse,
         int newPlayerPosXToUse,
         int newPlayerPosYToUse,
         int newCurrentLevelToUse,
         int newLevelTypeToUse,
         bool newMoveMapToUse,
         int iDelayToUse,
         int iSpeedToUse,
         bool newUnderWaterToUse);
    ~Pipe();

    void checkUse();
    void setEvent();

private:
    // ----- 0 = VERTICAL, 1 = HORIZONTAL -> VERTICAL, 2 = VERTICAL -> VERTICAL
    int iType;

    // ----- X, Y LEFT Block Position
    int iLX, iLY;
    // ----- X, Y RIGHT Block Position
    int iRX, iRY;

    int newPlayerPosX, newPlayerPosY;

    // ----- MAP LVL ID
    int newCurrentLevel;
    int newLevelType;
    bool newMoveMap;
    bool newUnderWater;

    int iDelay;

    int iSpeed;
};
