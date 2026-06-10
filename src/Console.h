#pragma once

#include "header.h"
#include <ea_data_structures/Structures/Vector.h>

class Console
{
public:
    void draw(SDL_Renderer& renderer);

    void print(int);
    void print(std::string text);

private:
    SDL_Rect rect {5, 5, 175, 105};

    EA::Vector<std::string> lines;

    int max = (rect.h - rect.y) / 12;
};
