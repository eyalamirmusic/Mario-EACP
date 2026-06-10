#include "Music.h"
#include "Core.h"
#include "SDL_mixer.h"
#include <ResEmbed/ResEmbed.h>

/* ******************************************** */

Music::Music()
{
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

    music.add(loadMusic("overworld"));
    music.add(loadMusic("overworld-fast"));
    music.add(loadMusic("underground"));
    music.add(loadMusic("underground-fast"));
    music.add(loadMusic("underwater"));
    music.add(loadMusic("underwater-fast"));
    music.add(loadMusic("castle"));
    music.add(loadMusic("castle-fast"));
    music.add(loadMusic("lowtime"));
    music.add(loadMusic("starmusic"));
    music.add(loadMusic("starmusic-fast"));
    music.add(loadMusic("scorering"));

    chunk.add(loadChunk("coin"));
    chunk.add(loadChunk("blockbreak"));
    chunk.add(loadChunk("blockhit"));
    chunk.add(loadChunk("boom"));
    chunk.add(loadChunk("bowserfall"));
    chunk.add(loadChunk("bridgebreak"));
    chunk.add(loadChunk("bulletbill"));
    chunk.add(loadChunk("death"));
    chunk.add(loadChunk("fire"));
    chunk.add(loadChunk("fireball"));
    chunk.add(loadChunk("gameover"));
    chunk.add(loadChunk("intermission"));
    chunk.add(loadChunk("jump"));
    chunk.add(loadChunk("jumpbig"));
    chunk.add(loadChunk("levelend"));
    chunk.add(loadChunk("lowtime"));
    chunk.add(loadChunk("mushroomappear"));
    chunk.add(loadChunk("mushroomeat"));
    chunk.add(loadChunk("oneup"));
    chunk.add(loadChunk("pause"));
    chunk.add(loadChunk("shrink"));
    chunk.add(loadChunk("rainboom"));
    chunk.add(loadChunk("shot"));
    chunk.add(loadChunk("shrink"));
    chunk.add(loadChunk("stomp"));
    chunk.add(loadChunk("swim"));
    chunk.add(loadChunk("vine"));
    chunk.add(loadChunk("castleend"));
    chunk.add(loadChunk("princessmusic"));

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

/* ******************************************** */

void Music::changeMusic(bool musicByLevel, bool forceChange)
{
    eMusic eNew = currentMusic;

    if (musicByLevel)
    {
        if (CCore::getMap().getInEvent() && CCore::getMap().getEvent().inEvent)
        {
            eNew = mNOTHING;
            playChunk(cINTERMISSION);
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
                    playChunk(cINTERMISSION);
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
        stopMusic();
        currentMusic = eNew;
        playMusic();
    }
}

void Music::playMusic()
{
    if (currentMusic != mNOTHING)
    {
        Mix_PlayMusic(music[currentMusic - 1], -1);
        musicStopped = false;
    }
    else
    {
        stopMusic();
    }
}

void Music::playMusic(eMusic musicID)
{
    if (musicID != mNOTHING)
    {
        Mix_PlayMusic(music[musicID - 1], -1);
        musicStopped = false;
        currentMusic = musicID;
    }
    else
    {
        stopMusic();
        currentMusic = mNOTHING;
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

/* ******************************************** */

void Music::playChunk(eChunk chunkID)
{
    Mix_VolumeChunk(chunk[(int) chunkID], volume);
    Mix_PlayChannel(-1, chunk[(int) chunkID], 0);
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
