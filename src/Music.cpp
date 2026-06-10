#include "Music.h"
#include "Core.h"
#include "SDL_mixer.h"
#include <ResEmbed/ResEmbed.h>

/* ******************************************** */

Music::Music()
{
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    music.push_back(loadMusic("overworld"));
    music.push_back(loadMusic("overworld-fast"));
    music.push_back(loadMusic("underground"));
    music.push_back(loadMusic("underground-fast"));
    music.push_back(loadMusic("underwater"));
    music.push_back(loadMusic("underwater-fast"));
    music.push_back(loadMusic("castle"));
    music.push_back(loadMusic("castle-fast"));
    music.push_back(loadMusic("lowtime"));
    music.push_back(loadMusic("starmusic"));
    music.push_back(loadMusic("starmusic-fast"));
    music.push_back(loadMusic("scorering"));

    chunk.push_back(loadChunk("coin"));
    chunk.push_back(loadChunk("blockbreak"));
    chunk.push_back(loadChunk("blockhit"));
    chunk.push_back(loadChunk("boom"));
    chunk.push_back(loadChunk("bowserfall"));
    chunk.push_back(loadChunk("bridgebreak"));
    chunk.push_back(loadChunk("bulletbill"));
    chunk.push_back(loadChunk("death"));
    chunk.push_back(loadChunk("fire"));
    chunk.push_back(loadChunk("fireball"));
    chunk.push_back(loadChunk("gameover"));
    chunk.push_back(loadChunk("intermission"));
    chunk.push_back(loadChunk("jump"));
    chunk.push_back(loadChunk("jumpbig"));
    chunk.push_back(loadChunk("levelend"));
    chunk.push_back(loadChunk("lowtime"));
    chunk.push_back(loadChunk("mushroomappear"));
    chunk.push_back(loadChunk("mushroomeat"));
    chunk.push_back(loadChunk("oneup"));
    chunk.push_back(loadChunk("pause"));
    chunk.push_back(loadChunk("shrink"));
    chunk.push_back(loadChunk("rainboom"));
    chunk.push_back(loadChunk("shot"));
    chunk.push_back(loadChunk("shrink"));
    chunk.push_back(loadChunk("stomp"));
    chunk.push_back(loadChunk("swim"));
    chunk.push_back(loadChunk("vine"));
    chunk.push_back(loadChunk("castleend"));
    chunk.push_back(loadChunk("princessmusic"));

    setVolume(100);
}

Music::~Music()
{
    for (unsigned int i = 0; i < music.size(); i++)
    {
        Mix_FreeMusic(music[i]);
    }

    music.clear();

    for (unsigned int i = 0; i < chunk.size(); i++)
    {
        Mix_FreeChunk(chunk[i]);
    }

    chunk.clear();
}

/* ******************************************** */

void Music::changeMusic(bool musicByLevel, bool forceChange)
{
    eMusic eNew = currentMusic;

    if (musicByLevel)
    {
        if (CCore::getMap().getInEvent() && CCore::getMap().getEvent().inEvent)
        {
            eNew = mNOTHING;
            PlayChunk(cINTERMISSION);
        }
        else
        {
            switch (CCore::getMap().getLevelType())
            {
                case 0:
                case 4:
                    eNew = CCore::getMap().getMapTime() > 90 ? mOVERWORLD
                                                             : mOVERWORLDFAST;
                    break;
                case 1:
                    eNew = CCore::getMap().getMapTime() > 90 ? mUNDERWORLD
                                                             : mUNDERWORLDFAST;
                    break;
                case 2:
                    eNew = CCore::getMap().getMapTime() > 90 ? mUNDERWATER
                                                             : mUNDERWATERFAST;
                    break;
                case 3:
                    eNew = CCore::getMap().getMapTime() > 90 ? mCASTLE : mCASTLEFAST;
                    break;
                case 100:
                    eNew = mNOTHING;
                    PlayChunk(cINTERMISSION);
                    CCore::getMap().setLevelType(0);
                    break;
                default:
                    eNew = mNOTHING;
                    break;
            }
        }
    }

    if (currentMusic != eNew || forceChange)
    {
        StopMusic();
        currentMusic = eNew;
        PlayMusic();
    }
}

void Music::PlayMusic()
{
    if (currentMusic != mNOTHING)
    {
        Mix_PlayMusic(music[currentMusic - 1], -1);
        musicStopped = false;
    }
    else
    {
        StopMusic();
    }
}

void Music::PlayMusic(eMusic musicID)
{
    if (musicID != mNOTHING)
    {
        Mix_PlayMusic(music[musicID - 1], -1);
        musicStopped = false;
        currentMusic = musicID;
    }
    else
    {
        StopMusic();
        currentMusic = mNOTHING;
    }
}

void Music::StopMusic()
{
    if (!musicStopped)
    {
        Mix_HaltMusic();
        musicStopped = true;
    }
}

void Music::PauseMusic()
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

/* ******************************************** */

void Music::PlayChunk(eChunk chunkID)
{
    Mix_VolumeChunk(chunk[chunkID], volume);
    Mix_PlayChannel(-1, chunk[chunkID], 0);
}

/* ******************************************** */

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
