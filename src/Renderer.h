#pragma once

#include "Geometry.h"

namespace eacp::Sprites
{
class SpriteRenderer;
}

class GameTexture;

// Mario-owned drawing seam: all game drawing goes through here, so game code
// stays in integer pixel / 0-255 colour space while EACP's float sprite
// renderer is the reusable backend. This adapter converts at the boundary.
// Blending is implied by the colour's alpha.
class Renderer
{
public:
    explicit Renderer(eacp::Sprites::SpriteRenderer& backend);

    void fillRect(const Rect& rect, const Color& color);

    // 1px outline
    void drawRect(const Rect& rect, const Color& color);

    void drawLineH(int x, int y, int length, const Color& color);
    void drawLineV(int x, int y, int length, const Color& color);

    void drawTexture(const GameTexture& texture,
                     const Rect& dst,
                     bool flipX,
                     bool flipY,
                     const Color& tint = {});
    void drawTexture(const GameTexture& texture,
                     const Rect& src,
                     const Rect& dst,
                     const Color& tint = {});

private:
    eacp::Sprites::SpriteRenderer* sprites = nullptr;
};
