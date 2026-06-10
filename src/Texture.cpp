#include "Texture.h"
#include "header.h"

using namespace std;

/* ******************************************** */

Texture::Texture(string)
{
    //IMG_LoadTexture(&renderer, fileName.c_str());
}

Texture::~Texture()
{
    SDL_DestroyTexture(texture);
}

/* ******************************************** */

void Texture::draw()
{
    Texture::draw(0, 0);
}

void Texture::draw(int, int) {}

/* ******************************************** */

SDL_Texture* Texture::getTexture()
{
    return texture;
}