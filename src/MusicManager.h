#pragma once

#include "SDL.h"
#include "SDL_mixer.h"
#include <string>
#include <ea_data_structures/Structures/Vector.h>

class MusicManager
{
public:
    Mix_Music* loadMusic(std::string fileName);

    void PlayMusic();

private:
    EA::Vector<Mix_Music*> music;

    EA::Vector<Mix_Chunk*> chunk;
};
