#include "SpriteRenderer.h"

using namespace eacp::GPU;

void SpriteShader::define()
{
    auto corner = vertexInput(&SpriteVertex::corner);

    auto game = dstPos + corner * dstSize;
    auto ndcX = game.x() / screenSize.x() * 2.0f - 1.0f;
    auto ndcY = 1.0f - game.y() / screenSize.y() * 2.0f;
    setPosition(float4(ndcX, ndcY, 0.0f, 1.0f));

    auto uv = uv0 + corner * (uv1 - uv0);
    setFragment(sample(image, varying(uv)) * tint);
}

namespace
{
constexpr SpriteVertex unitQuad[] = {
    {{0.0f, 0.0f}},
    {{1.0f, 0.0f}},
    {{1.0f, 1.0f}},
    {{0.0f, 0.0f}},
    {{1.0f, 1.0f}},
    {{0.0f, 1.0f}},
};

constexpr unsigned char whitePixel[] = {255, 255, 255, 255};

// Built manually instead of through ShaderProgram::prepare(), which has no way
// to enable blending; everything the game draws is alpha-blended.
RenderPipelineDescriptor blendedDescriptor(const ShaderLibrary& library,
                                           const VertexLayout& vertexLayout,
                                           int sampleCount)
{
    auto descriptor = RenderPipelineDescriptor {};
    descriptor.library = &library;
    descriptor.vertexLayout = vertexLayout;
    descriptor.sampleCount = sampleCount;
    descriptor.blending = true;
    return descriptor;
}
} // namespace

SpriteRenderer::SpriteRenderer(int gameWidth, int gameHeight, int sampleCount)
    : library(Device::shared(), shader.source()),
      pipeline(Device::shared(),
               blendedDescriptor(library, shader.vertexLayout(), sampleCount)),
      white(whitePixel, 1, 1)
{
    shader.setVertices(unitQuad);
    shader.screenSize = std::array {(float) gameWidth, (float) gameHeight};
}

void SpriteRenderer::begin(RenderPass& passToUse)
{
    pass = &passToUse;
    pass->setPipeline(pipeline);
    pass->setVertexBuffer(shader.vertices());
}

void SpriteRenderer::drawQuad(const Texture& texture,
                              const Rect& dst,
                              float u0,
                              float v0,
                              float u1,
                              float v1,
                              const Color& tint)
{
    shader.dstPos = std::array {(float) dst.x, (float) dst.y};
    shader.dstSize = std::array {(float) dst.w, (float) dst.h};
    shader.uv0 = std::array {u0, v0};
    shader.uv1 = std::array {u1, v1};
    shader.tint = std::array {(float) tint.r / 255.0f,
                              (float) tint.g / 255.0f,
                              (float) tint.b / 255.0f,
                              (float) tint.a / 255.0f};
    shader.image = texture;

    pass->setVertexUniforms(shader);
    pass->setFragmentUniforms(shader);
    shader.bindTextures(*pass);
    pass->draw(6);
}

void SpriteRenderer::drawTexture(const GameTexture& texture,
                                 const Rect& dst,
                                 bool flipX,
                                 bool flipY,
                                 const Color& tint)
{
    drawQuad(texture.getTexture(),
             dst,
             flipX ? 1.0f : 0.0f,
             flipY ? 1.0f : 0.0f,
             flipX ? 0.0f : 1.0f,
             flipY ? 0.0f : 1.0f,
             tint);
}

void SpriteRenderer::drawTexture(const GameTexture& texture,
                                 const Rect& src,
                                 const Rect& dst,
                                 const Color& tint)
{
    const auto width = (float) texture.getWidth();
    const auto height = (float) texture.getHeight();

    drawQuad(texture.getTexture(),
             dst,
             (float) src.x / width,
             (float) src.y / height,
             (float) (src.x + src.w) / width,
             (float) (src.y + src.h) / height,
             tint);
}

void SpriteRenderer::fillRect(const Rect& rect, const Color& color)
{
    drawQuad(white.getTexture(), rect, 0.0f, 0.0f, 1.0f, 1.0f, color);
}

void SpriteRenderer::drawRect(const Rect& rect, const Color& color)
{
    fillRect({rect.x, rect.y, rect.w, 1}, color);
    fillRect({rect.x, rect.y + rect.h - 1, rect.w, 1}, color);
    fillRect({rect.x, rect.y, 1, rect.h}, color);
    fillRect({rect.x + rect.w - 1, rect.y, 1, rect.h}, color);
}

void SpriteRenderer::drawLineH(int x, int y, int length, const Color& color)
{
    fillRect({x, y, length + 1, 1}, color);
}

void SpriteRenderer::drawLineV(int x, int y, int length, const Color& color)
{
    fillRect({x, y, 1, length + 1}, color);
}
