#pragma once

#include "SDL.h"
#include "SDL_mixer.h"
#include <string>
#include <vector>

class MusicManager
{
public:
    Mix_Music* loadMusic(std::string fileName);

    void PlayMusic();

private:
    std::vector<Mix_Music*> music;

    std::vector<Mix_Chunk*> chunk;
};
