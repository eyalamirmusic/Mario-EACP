#pragma once

#include "SDL.h"
#include "SDL_mixer.h"
#include <string>
#include <vector>

class MusicManager
{
public:
    MusicManager();
    ~MusicManager();

    Mix_Music* loadMusic(std::string fileName);

    void PlayMusic();

private:
    std::vector<Mix_Music*> vMusic;

    std::vector<Mix_Chunk*> vChunk;
};
