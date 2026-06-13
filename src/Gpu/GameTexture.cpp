#include "GameTexture.h"
#include <ResEmbed/ResEmbed.h>
#include <eacp/Graphics/Image/Image.h>

namespace
{
eacp::GPU::Texture loadEmbedded(const std::string& fileName)
{
    auto res = ResEmbed::get(fileName + ".png", "Images");
    auto image = eacp::Graphics::Image::decode((const std::uint8_t*) res.asRaw(),
                                               res.getSize());

    // The legacy SDL colorkey: magenta texels become fully transparent.
    auto pixels = image.pixels();

    for (int i = 0; i + 3 < (int) pixels.size(); i += 4)
    {
        if (pixels[i] == 255 && pixels[i + 1] == 0 && pixels[i + 2] == 255)
        {
            pixels[i + 3] = 0;
        }
    }

    auto keyed =
        eacp::Graphics::Image(image.width(), image.height(), std::move(pixels));

    // Nearest filtering keeps the pixel art crisp at the game's integer scale.
    return eacp::GPU::Device::shared().makeTexture(
        keyed, eacp::GPU::TextureFilter::Nearest);
}
} // namespace

GameTexture::GameTexture(const std::string& fileName)
    : texture(loadEmbedded(fileName))
{
}

int GameTexture::getWidth() const
{
    return texture.width();
}

int GameTexture::getHeight() const
{
    return texture.height();
}

const eacp::GPU::Texture& GameTexture::getTexture() const
{
    return texture;
}
