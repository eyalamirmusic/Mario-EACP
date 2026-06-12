#pragma once

#include "header.h"
#include <ea_data_structures/Structures/Vector.h>

class Event
{
public:
    enum class animationType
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

    enum class eventType
    {
        eNormal,
        eEnd,
        eBossEnd,
    };

    void normal();
    void end();

    void resetData();

    // ----- Methods

    void draw(Renderer& renderer);

    void animation();
    void newLevel();

    void resetRedraw();

private:
    bool state = true; // true = OLD, false = NEW
    int stepID = 0;

public:
    EA::Vector<animationType> oldDir;
    EA::Vector<int> oldLength;

    EA::Vector<animationType> newDir;
    EA::Vector<int> newLength;

    EA::Vector<int> reDrawX;
    EA::Vector<int> reDrawY;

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
