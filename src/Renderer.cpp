#include "Renderer.h"
#include "Gpu/GameTexture.h"

#include <eacp/Sprites/Sprites.h>

namespace
{
// Integer pixel rect -> EACP's float rect.
eacp::Graphics::Rect toRect(const Rect& rect)
{
    return {(float) rect.x, (float) rect.y, (float) rect.w, (float) rect.h};
}

// 0-255 RGBA -> EACP's 0-1 float colour.
eacp::Graphics::Color toColor(const Color& color)
{
    return {(float) color.r / 255.0f,
            (float) color.g / 255.0f,
            (float) color.b / 255.0f,
            (float) color.a / 255.0f};
}
} // namespace

Renderer::Renderer(eacp::Sprites::SpriteRenderer& backend)
    : sprites(&backend)
{
}

void Renderer::fillRect(const Rect& rect, const Color& color)
{
    sprites->fillRect(toRect(rect), toColor(color));
}

void Renderer::drawRect(const Rect& rect, const Color& color)
{
    sprites->drawRect(toRect(rect), toColor(color));
}

void Renderer::drawLineH(int x, int y, int length, const Color& color)
{
    // Endpoints inclusive (the original line drawing's behaviour): a length-L
    // line spans L+1 pixels.
    sprites->fillRect({(float) x, (float) y, (float) length + 1.0f, 1.0f},
                      toColor(color));
}

void Renderer::drawLineV(int x, int y, int length, const Color& color)
{
    sprites->fillRect({(float) x, (float) y, 1.0f, (float) length + 1.0f},
                      toColor(color));
}

void Renderer::drawTexture(const GameTexture& texture,
                           const Rect& dst,
                           bool flipX,
                           bool flipY,
                           const Color& tint)
{
    sprites->drawTexture(
        texture.getTexture(), toRect(dst), flipX, flipY, toColor(tint));
}

void Renderer::drawTexture(const GameTexture& texture,
                           const Rect& src,
                           const Rect& dst,
                           const Color& tint)
{
    sprites->drawTexture(
        texture.getTexture(), toRect(src), toRect(dst), toColor(tint));
}
