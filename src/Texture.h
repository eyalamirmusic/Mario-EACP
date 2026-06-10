#pragma once

#include <string>
#include <SDL.h>
#include <SDL_image.h>

class Texture
{
public:
    Texture(std::string fileName);
    ~Texture();

    void draw();
    void draw(int offsetX, int offsetY);

    SDL_Texture* getTexture();

private:
    SDL_Texture* texture;
};
