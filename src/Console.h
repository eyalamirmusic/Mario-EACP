#pragma once

#include "header.h"
#include <vector>

class Console
{
public:
    Console();
    ~Console();

    void Draw(SDL_Renderer* rR);

    void print(int);
    void print(std::string sPrint);

private:
    SDL_Rect rRect;

    std::vector<std::string> vPrint;

    unsigned int iMax;
};
