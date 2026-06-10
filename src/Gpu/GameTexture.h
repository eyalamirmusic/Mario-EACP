#pragma once

#include <eacp/GPU/GPU.h>
#include <string>

// A game image on the GPU: the embedded PNG decoded with the legacy magenta
// colorkey baked into alpha, uploaded as a Nearest-filtered RGBA8 texture so
// the pixel art stays crisp at integer scales.
class GameTexture
{
public:
    explicit GameTexture(const std::string& fileName);

    // Raw RGBA pixels, e.g. the renderer's 1x1 white texture for fills
    GameTexture(const void* rgbaPixels, int width, int height);

    int getWidth() const;
    int getHeight() const;
    const eacp::GPU::Texture& getTexture() const;

private:
    eacp::GPU::Texture texture;
};
