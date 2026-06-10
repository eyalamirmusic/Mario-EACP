#pragma once

#include "SDL_mixer.h"
#include <string>
#include <ea_data_structures/Structures/Vector.h>

class Music
{
public:
    enum eMusic
    {
        mNOTHING,
        mOVERWORLD,
        mOVERWORLDFAST,
        mUNDERWORLD,
        mUNDERWORLDFAST,
        mUNDERWATER,
        mUNDERWATERFAST,
        mCASTLE,
        mCASTLEFAST,
        mLOWTIME,
        mSTAR,
        mSTARFAST,
        mSCORERING,
    };

    enum eChunk
    {
        cCOIN,
        cBLOCKBREAK,
        cBLOCKHIT,
        cBOOM,
        cBOWSERFALL,
        cBRIDGEBREAK,
        cBULLETBILL,
        cDEATH,
        cFIRE,
        cFIREBALL,
        cGAMEOVER,
        cINTERMISSION,
        cJUMP,
        cJUMPBIG,
        cLEVELEND,
        cLOWTIME,
        cMUSHROOMAPPER,
        cMUSHROOMMEAT,
        cONEUP,
        cPASUE,
        cPIPE,
        cRAINBOOM,
        cSHOT,
        cSHRINK,
        cSTOMP,
        cSWIM,
        cVINE,
        cCASTLEEND,
        cPRINCESSMUSIC,
    };

    Music();
    ~Music();

    void changeMusic(bool musicByLevel, bool forceChange);

    void PlayMusic();
    void PlayMusic(eMusic musicID);
    void StopMusic();
    void PauseMusic();

    void PlayChunk(eChunk chunkID);

    Mix_Music* loadMusic(std::string fileName);
    Mix_Chunk* loadChunk(std::string fileName);

    // -- get & set

    int getVolume();
    void setVolume(int volumeToUse);

private:
    EA::Vector<Mix_Music*> music;
    EA::Vector<Mix_Chunk*> chunk;

    int volume;

public:
    bool musicStopped;

    eMusic currentMusic = mNOTHING;
};
