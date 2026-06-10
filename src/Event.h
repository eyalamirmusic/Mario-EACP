#pragma once

#include "header.h"
#include <vector>

class Event
{
public:
    enum animationType
    {
        eTOP,
        eRIGHT,
        eRIGHTEND,
        eBOT,
        eLEFT,
        eBOTRIGHTEND,
        eENDBOT1,
        eENDBOT2,
        eENDPOINTS,
        eDEATHNOTHING,
        eDEATHTOP,
        eDEATHBOT,
        eNOTHING,
        ePLAYPIPERIGHT,
        ePLAYPIPETOP,
        eLOADINGMENU,
        eGAMEOVER,
        eBOSSEND1,
        eBOSSEND2,
        eBOSSEND3,
        eBOSSEND4,
        eBOTRIGHTBOSS,
        eBOSSTEXT1,
        eBOSSTEXT2,
        eENDGAMEBOSSTEXT1,
        eENDGAMEBOSSTEXT2,
        eMARIOSPRITE1,
        eVINE1,
        eVINE2,
        eVINESPAWN,
    };

    enum eventType
    {
        eNormal,
        eEnd,
        eBossEnd,
    };

    void Normal();
    void end();

    void resetData();

    // ----- Methods

    void Draw(SDL_Renderer& renderer);

    void Animation();
    void newLevel();

    void resetRedraw();

private:
    bool state = true; // true = OLD, false = NEW
    unsigned int stepID = 0;

public:
    std::vector<animationType> oldDir;
    std::vector<int> oldLength;

    std::vector<animationType> newDir;
    std::vector<int> newLength;

    std::vector<int> reDrawX;
    std::vector<int> reDrawY;

    eventType eventTypeID;

    int speed;

    int newLevelType;
    int newMapXPos;
    int newPlayerXPos;
    int newPlayerYPos;
    bool newMoveMap;

    unsigned int time = 0;
    int delay = 0;

    int newCurrentLevel;
    bool inEvent;
    bool newUnderWater = false;

    bool endGame = false;
};
