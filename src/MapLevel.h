#pragma once

class MapLevel
{
public:
    MapLevel(int blockIDToUse);

    void startBlockAnimation();

    int updateYPos();

    /* ----- get & set ----- */

    int getBlockID();
    void setBlockID(int blockIDToUse);

    int getYPos();

    int getNumOfUse();
    void setNumOfUse(int numOfUseToUse);

    bool getSpawnMushroom();
    void setSpawnMushroom(bool spawnMushroomToUse);
    bool getPowerUP();
    void setPowerUP(bool powerUPToUse);
    bool getSpawnStar();
    void setSpawnStar(bool spawnStarToUse);

private:
    int blockID;

    bool spawnMushroom = false;
    bool powerUP = true; // -- true = powerUP, false = 1UP
    bool spawnStar = false;
    int numOfUse = 0;

    // ----- animation -----

    bool blockAnimation = false;
    int yPos = 0;
    bool yDirection = true; // ----- true TOP, false BOTTOM

    // ----- animation -----
};
