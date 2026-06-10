#pragma once

#include "../Geometry.h"
#include "GameTexture.h"

#include <eacp/GPU/GPU.h>

struct SpriteVertex
{
    float corner[2];
};

// The sprite shader: a unit quad stretched to a destination rect in game
// pixels, sampling a sub-rect of the bound texture, multiplied by a tint.
class SpriteShader final : public eacp::GPU::ShaderProgram
{
public:
    eacp::GPU::Uniform<eacp::GPU::Float2> screenSize;
    eacp::GPU::Uniform<eacp::GPU::Float2> dstPos;
    eacp::GPU::Uniform<eacp::GPU::Float2> dstSize;
    eacp::GPU::Uniform<eacp::GPU::Float2> uv0;
    eacp::GPU::Uniform<eacp::GPU::Float2> uv1;
    eacp::GPU::Uniform<eacp::GPU::Float4> tint;
    eacp::GPU::Uniform<eacp::GPU::Texture2D> image;

    EACP_SHADER(screenSize, dstPos, dstSize, uv0, uv1, tint, image)

    SpriteShader() { compile(); }

    void define() override;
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
    void begin(eacp::GPU::RenderPass& passToUse);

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
    void drawQuad(const eacp::GPU::Texture& texture,
                  const Rect& dst,
                  float u0,
                  float v0,
                  float u1,
                  float v1,
                  const Color& tint);

    SpriteShader shader;
    eacp::GPU::ShaderLibrary library;
    eacp::GPU::RenderPipeline pipeline;
    GameTexture white;
    eacp::GPU::RenderPass* pass = nullptr;
};
