#pragma once

class MapLevel
{
public:
    MapLevel();
    MapLevel(int iBlockIDToUse);
    ~MapLevel();

    void startBlockAnimation();

    int updateYPos();

    /* ----- get & set ----- */

    int getBlockID();
    void setBlockID(int iBlockIDToUse);

    int getYPos();

    int getNumOfUse();
    void setNumOfUse(int iNumOfUseToUse);

    bool getSpawnMushroom();
    void setSpawnMushroom(bool spawnMushroomToUse);
    bool getPowerUP();
    void setPowerUP(bool powerUPToUse);
    bool getSpawnStar();
    void setSpawnStar(bool spawnStarToUse);

private:
    int iBlockID;

    bool spawnMushroom;
    bool powerUP; // -- true = powerUP, false = 1UP
    bool spawnStar;
    int iNumOfUse;

    // ----- Animation -----

    bool blockAnimation;
    int iYPos;
    bool bYDirection; // ----- true TOP, false BOTTOM

    // ----- Animation -----
};
