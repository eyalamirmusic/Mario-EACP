#include "Music.h"
#include "Core.h"
#include "SDL.h"
#include "SDL_mixer.h"
#include <ResEmbed/ResEmbed.h>

Music::Music()
{
    // SDL_MAIN_HANDLED build: tell SDL main() is not SDL's before any init
    SDL_SetMainReady();
    SDL_InitSubSystem(SDL_INIT_AUDIO);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    // ----- Order must match the eMusic enum (skipping mNOTHING)
    static const char* const musicFiles[] = {"overworld",
                                             "overworld-fast",
                                             "underground",
                                             "underground-fast",
                                             "underwater",
                                             "underwater-fast",
                                             "castle",
                                             "castle-fast",
                                             "lowtime",
                                             "starmusic",
                                             "starmusic-fast",
                                             "scorering"};

    for (const char* fileName: musicFiles)
    {
        music.add(loadMusic(fileName));
    }

    // ----- Order must match the eChunk enum ("shrink" doubles as cPIPE)
    static const char* const chunkFiles[] = {
        "coin",        "blockbreak",     "blockhit",    "boom",         "bowserfall",
        "bridgebreak", "bulletbill",     "death",       "fire",         "fireball",
        "gameover",    "intermission",   "jump",        "jumpbig",      "levelend",
        "lowtime",     "mushroomappear", "mushroomeat", "oneup",        "pause",
        "shrink",      "rainboom",       "shot",        "shrink",       "stomp",
        "swim",        "vine",           "castleend",   "princessmusic"};

    for (const char* fileName: chunkFiles)
    {
        chunk.add(loadChunk(fileName));
    }

    setVolume(100);
}

Music::~Music()
{
    for (Mix_Music* m: music)
    {
        Mix_FreeMusic(m);
    }

    music.clear();

    for (Mix_Chunk* c: chunk)
    {
        Mix_FreeChunk(c);
    }

    chunk.clear();
}

void Music::changeMusic(bool musicByLevel, bool forceChange)
{
    eMusic eNew = currentMusic;

    if (musicByLevel)
    {
        if (CCore::getMap().getInEvent() && CCore::getMap().getEvent().inEvent)
        {
            eNew = eMusic::mNOTHING;
            playChunk(eChunk::cINTERMISSION);
        }
        else
        {
            switch (CCore::getMap().getLevelType())
            {
                case 0:
                case 4:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mOVERWORLD
                                                             : eMusic::mOVERWORLDFAST;
                    break;
                case 1:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mUNDERWORLD
                                                             : eMusic::mUNDERWORLDFAST;
                    break;
                case 2:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mUNDERWATER
                                                             : eMusic::mUNDERWATERFAST;
                    break;
                case 3:
                    eNew = CCore::getMap().getMapTime() > 90 ? eMusic::mCASTLE
                                                             : eMusic::mCASTLEFAST;
                    break;
                case 100:
                    eNew = eMusic::mNOTHING;
                    playChunk(eChunk::cINTERMISSION);
                    CCore::getMap().setLevelType(0);
                    break;
                default:
                    eNew = eMusic::mNOTHING;
                    break;
            }
        }
    }

    if (currentMusic != eNew || forceChange)
    {
        stopMusic();
        currentMusic = eNew;
        playMusic();
    }
}

void Music::playMusic()
{
    if (currentMusic != eMusic::mNOTHING)
    {
        Mix_PlayMusic(music[(int) currentMusic - 1], -1);
        musicStopped = false;
    }
    else
    {
        stopMusic();
    }
}

void Music::playMusic(eMusic musicID)
{
    if (musicID != eMusic::mNOTHING)
    {
        Mix_PlayMusic(music[(int) musicID - 1], -1);
        musicStopped = false;
        currentMusic = musicID;
    }
    else
    {
        stopMusic();
        currentMusic = eMusic::mNOTHING;
    }
}

void Music::stopMusic()
{
    if (!musicStopped)
    {
        Mix_HaltMusic();
        musicStopped = true;
    }
}

void Music::pauseMusic()
{
    if (Mix_PausedMusic() == 1)
    {
        Mix_ResumeMusic();
        musicStopped = false;
    }
    else
    {
        Mix_PauseMusic();
        musicStopped = true;
    }
}

void Music::playChunk(eChunk chunkID)
{
    Mix_VolumeChunk(chunk[(int) chunkID], volume);
    Mix_PlayChannel(-1, chunk[(int) chunkID], 0);
}

Mix_Music* Music::loadMusic(std::string fileName)
{
    auto res = ResEmbed::get(fileName + ".wav", "Sounds");
    return Mix_LoadMUS_RW(SDL_RWFromConstMem(res.asRaw(), res.getSize()), 1);
}

Mix_Chunk* Music::loadChunk(std::string fileName)
{
    auto res = ResEmbed::get(fileName + ".wav", "Sounds");
    return Mix_LoadWAV_RW(SDL_RWFromConstMem(res.asRaw(), res.getSize()), 1);
}

int Music::getVolume()
{
    return volume;
}

void Music::setVolume(int volumeToUse)
{
    volume = volumeToUse;
    Mix_VolumeMusic(volumeToUse);
}
