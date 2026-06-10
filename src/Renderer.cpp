#include "Renderer.h"
#include "Gpu/SpriteRenderer.h"

Renderer::Renderer(SpriteRenderer& backend): sprites(&backend) {}

void Renderer::fillRect(const Rect& rect, const Color& color)
{
    sprites->fillRect(rect, color);
}

void Renderer::drawRect(const Rect& rect, const Color& color)
{
    sprites->drawRect(rect, color);
}

void Renderer::drawLineH(int x, int y, int length, const Color& color)
{
    sprites->drawLineH(x, y, length, color);
}

void Renderer::drawLineV(int x, int y, int length, const Color& color)
{
    sprites->drawLineV(x, y, length, color);
}

void Renderer::drawTexture(const GameTexture& texture,
                           const Rect& dst,
                           bool flipX,
                           bool flipY,
                           const Color& tint)
{
    sprites->drawTexture(texture, dst, flipX, flipY, tint);
}

void Renderer::drawTexture(const GameTexture& texture,
                           const Rect& src,
                           const Rect& dst,
                           const Color& tint)
{
    sprites->drawTexture(texture, src, dst, tint);
}
