#include "IMG.h"
#include "Gpu/GameTexture.h"
#include "Renderer.h"

CIMG::CIMG() {}

CIMG::CIMG(std::string fileName, Renderer& renderer)
{
    setIMG(fileName, renderer);
}

CIMG::~CIMG() {}

void CIMG::draw(Renderer& renderer, int xOffset, int yOffset, const Color& tint)
{
    rect.x = xOffset;
    rect.y = yOffset;

    renderer.drawTexture(*img, rect, false, false, tint);
}

void CIMG::draw(Renderer& renderer, int xOffset, int yOffset, bool rotate)
{
    rect.x = xOffset;
    rect.y = yOffset;

    // The legacy SDL path drew "rotated" sprites as 180 degrees + vertical
    // flip, which is a horizontal mirror.
    renderer.drawTexture(*img, rect, rotate, false);
}

void CIMG::drawVert(Renderer& renderer, int xOffset, int yOffset)
{
    rect.x = xOffset;
    rect.y = yOffset;

    // 180 degrees + horizontal flip in the legacy path = vertical mirror
    renderer.drawTexture(*img, rect, false, true);
}

void CIMG::draw(Renderer& renderer, Rect crop, Rect rect, const Color& tint)
{
    renderer.drawTexture(*img, crop, rect, tint);
}

void CIMG::setIMG(std::string fileName, Renderer&)
{
    img = new GameTexture(fileName);

    rect.x = 0;
    rect.y = 0;
    rect.w = img->getWidth();
    rect.h = img->getHeight();
}
