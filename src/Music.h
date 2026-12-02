#pragma once

#include <memory>

// The game's audio: 12 looping music tracks and 29 one-shot sound effects,
// decoded from the embedded WAVs and played through a MakeASound MSampler Mixer
// on the default output device. MakeASound stays out of this header (Impl), as
// almost every source file includes it through CFG.h.
//
// One thread only: every member is called from the message (main) thread, which
// runs the game's update ticks and input. The Mixer's command queue has a single
// producer, and its samples must be made on the message thread.
class Music
{
public:
    enum class eMusic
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

    enum class eChunk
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

    Music(const Music&) = delete;
    Music& operator=(const Music&) = delete;

    void changeMusic(bool musicByLevel, bool forceChange);

    void playMusic();
    void playMusic(eMusic musicID);
    void stopMusic();
    void pauseMusic();

    void playChunk(eChunk chunkID);

    // -- get & set

    // 0..100, on SDL_mixer's old 0..128 scale: 100 is a gain of 100/128. Applies
    // to the music and to each sound effect as it starts.
    int getVolume();
    void setVolume(int volumeToUse);

private:
    struct Impl;
    std::unique_ptr<Impl> impl;

    int volume = 100;

public:
    bool musicStopped = false;

    eMusic currentMusic = eMusic::mNOTHING;
};
