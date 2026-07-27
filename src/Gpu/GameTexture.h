#pragma once

#include <eacp/GPU/GPU.h>
#include <string>

// A game image on the GPU: the embedded PNG decoded with the legacy magenta
// colorkey baked into alpha, uploaded as an RGBA8 texture. Filtering is not a
// property of the texture in EACP - it belongs to the shader that samples it -
// and the sprite renderer's default is Nearest, which is what keeps the pixel
// art crisp at the game's integer scale.
class GameTexture
{
public:
    explicit GameTexture(const std::string& fileName);

    int getWidth() const;
    int getHeight() const;
    const eacp::GPU::Texture& getTexture() const;

private:
    eacp::GPU::Texture texture;
};
