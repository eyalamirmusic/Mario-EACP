#pragma once

#include "../Geometry.h"
#include "GameTexture.h"

#include <eacp/GPU/GPU.h>

struct SpriteVertex
{
    float corner[2];
};

using namespace eacp::GPU;
// The sprite shader: a unit quad stretched to a destination rect in game
// pixels, sampling a sub-rect of the bound texture, multiplied by a tint.
struct SpriteShader final : ShaderProgram
{
    SpriteShader() { compile(); }

    void define() override;

    Uniform<Float2> screenSize;
    Uniform<Float2> dstPos;
    Uniform<Float2> dstSize;
    Uniform<Float2> uv0;
    Uniform<Float2> uv1;
    Uniform<Float4> tint;
    Uniform<Texture2D> image;

    EACP_SHADER(screenSize, dstPos, dstSize, uv0, uv1, tint, image)
};

// 2D renderer for the game: textured quads and untextured primitives (drawn
// with a 1x1 white texture) share one always-blended pipeline. Game code draws
// in the fixed game-pixel space; the shader maps it to clip space, which lands
// on an exact 2x integer scale on retina drawables.
class SpriteRenderer
{
public:
    SpriteRenderer(int gameWidth, int gameHeight, int sampleCount);

    // Call once per frame with the pass, before any draw call.
    void begin(RenderPass& passToUse);

    void drawTexture(const GameTexture& texture,
                     const Rect& dst,
                     bool flipX,
                     bool flipY,
                     const Color& tint = {});
    void drawTexture(const GameTexture& texture,
                     const Rect& src,
                     const Rect& dst,
                     const Color& tint = {});

    void fillRect(const Rect& rect, const Color& color);

    // 1px outline
    void drawRect(const Rect& rect, const Color& color);

    // Axis-aligned lines, endpoints inclusive (SDL_RenderDrawLine semantics)
    void drawLineH(int x, int y, int length, const Color& color);
    void drawLineV(int x, int y, int length, const Color& color);

private:
    void drawQuad(const Texture& texture,
                  const Rect& dst,
                  float u0,
                  float v0,
                  float u1,
                  float v1,
                  const Color& tint);

    SpriteShader shader;
    ShaderLibrary library;
    RenderPipeline pipeline;
    GameTexture white;
    RenderPass* pass = nullptr;
};
