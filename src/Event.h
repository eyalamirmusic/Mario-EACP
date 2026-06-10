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

    Event();
    ~Event();

    void Normal();
    void end();

    void resetData();

    // ----- Methods

    void Draw(SDL_Renderer* rR);

    void Animation();
    void newLevel();

    void resetRedraw();

private:
    bool bState; // true = OLD, false = NEW
    unsigned int stepID;

public:
    std::vector<animationType> vOLDDir;
    std::vector<int> vOLDLength;

    std::vector<animationType> vNEWDir;
    std::vector<int> vNEWLength;

    std::vector<int> reDrawX;
    std::vector<int> reDrawY;

    eventType eventTypeID;

    int iSpeed;

    int newLevelType;
    int newMapXPos;
    int newPlayerXPos;
    int newPlayerYPos;
    bool newMoveMap;

    unsigned int iTime;
    int iDelay;

    int newCurrentLevel;
    bool inEvent;
    bool newUnderWater;

    bool endGame;
};
