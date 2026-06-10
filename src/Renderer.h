#pragma once

#include "Geometry.h"

class GameTexture;
class SpriteRenderer;

// Mario-owned drawing seam: all drawing goes through here so game code stays
// independent of the backend (EACP GPU via SpriteRenderer). Blending is
// implied by the color's alpha.
class Renderer
{
public:
    explicit Renderer(SpriteRenderer& backend);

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
    SpriteRenderer* sprites = nullptr;
};
