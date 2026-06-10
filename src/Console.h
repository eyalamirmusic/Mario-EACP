#pragma once

#include "header.h"
#include <vector>

class Console
{
public:
    void Draw(SDL_Renderer& renderer);

    void print(int);
    void print(std::string text);

private:
    SDL_Rect rect {5, 5, 175, 105};

    std::vector<std::string> lines;

    unsigned int max = (rect.h - rect.y) / 12;
};
