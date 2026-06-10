#include "GameTexture.h"
#include <ResEmbed/ResEmbed.h>
#include <eacp/Graphics/Image/Image.h>

namespace
{
eacp::GPU::TextureDescriptor pixelArtDescriptor(int width, int height)
{
    auto descriptor = eacp::GPU::TextureDescriptor {};
    descriptor.width = width;
    descriptor.height = height;
    descriptor.format = eacp::GPU::TextureFormat::RGBA8Unorm;
    descriptor.filter = eacp::GPU::TextureFilter::Nearest;
    descriptor.addressMode = eacp::GPU::TextureAddressMode::Clamp;
    return descriptor;
}

eacp::GPU::Texture loadEmbedded(const std::string& fileName)
{
    auto res = ResEmbed::get(fileName + ".png", "Images");
    auto image = eacp::Graphics::Image::decode((const std::uint8_t*) res.asRaw(),
                                               res.getSize());

    // The legacy SDL colorkey: magenta texels become fully transparent
    auto pixels = image.pixels();

    for (int i = 0; i + 3 < (int) pixels.size(); i += 4)
    {
        if (pixels[i] == 255 && pixels[i + 1] == 0 && pixels[i + 2] == 255)
        {
            pixels[i + 3] = 0;
        }
    }

    return eacp::GPU::Device::shared().makeTexture(
        pixelArtDescriptor(image.width(), image.height()), pixels.data());
}
} // namespace

GameTexture::GameTexture(const std::string& fileName)
    : texture(loadEmbedded(fileName))
{
}

GameTexture::GameTexture(const void* rgbaPixels, int width, int height)
    : texture(eacp::GPU::Device::shared().makeTexture(
          pixelArtDescriptor(width, height), rgbaPixels))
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
