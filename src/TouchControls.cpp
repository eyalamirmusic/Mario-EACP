#include "TouchControls.h"
#include "CFG.h"
#include "Renderer.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

using namespace eacp;

namespace
{
// Linear: the shapes are drawn at whatever size the window gives them, and
// nearest sampling would stair-step their edges.
constexpr auto smooth = GPU::TextureSampling {GPU::TextureFilter::Linear};

constexpr auto idleFill = Graphics::Color {0.0f, 0.0f, 0.0f, 0.4f};
constexpr auto heldFill = Graphics::Color {1.0f, 1.0f, 1.0f, 0.45f};
constexpr auto border = Graphics::Color {1.0f, 1.0f, 1.0f, 0.3f};
constexpr auto backdrop = Graphics::Color {1.0f, 1.0f, 1.0f, 0.12f};
constexpr auto symbol = Graphics::Color {1.0f, 1.0f, 1.0f, 0.85f};

void setWhite(Graphics::ImageData& pixels, int index, float coverage)
{
    pixels[index] = 255;
    pixels[index + 1] = 255;
    pixels[index + 2] = 255;
    pixels[index + 3] = (std::uint8_t) std::lround(coverage * 255.0f);
}

// A white disc filling the image, its edge antialiased over one pixel.
Graphics::Image makeDisc(int size)
{
    auto pixels = Graphics::ImageData(size * size * 4);
    const auto radius = (float) size * 0.5f;

    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            const auto dx = (float) x + 0.5f - radius;
            const auto dy = (float) y + 0.5f - radius;
            const auto distance = std::sqrt(dx * dx + dy * dy);
            setWhite(pixels,
                     (y * size + x) * 4,
                     std::clamp(radius - distance, 0.0f, 1.0f));
        }
    }

    return {size, size, std::move(pixels)};
}

// Which side of the edge a to b the point is on.
float edge(Graphics::Point a, Graphics::Point b, Graphics::Point p)
{
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

// A white triangle pointing up, its edges antialiased by supersampling.
Graphics::Image makeArrow(int size)
{
    constexpr int samples = 4;

    auto pixels = Graphics::ImageData(size * size * 4);
    const auto extent = (float) size;
    const auto tip = Graphics::Point {extent * 0.5f, extent * 0.12f};
    const auto baseRight = Graphics::Point {extent * 0.92f, extent * 0.88f};
    const auto baseLeft = Graphics::Point {extent * 0.08f, extent * 0.88f};

    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            int inside = 0;

            for (int sy = 0; sy < samples; ++sy)
            {
                for (int sx = 0; sx < samples; ++sx)
                {
                    const auto p =
                        Graphics::Point {(float) x + ((float) sx + 0.5f) / samples,
                                         (float) y + ((float) sy + 0.5f) / samples};

                    if (edge(tip, baseRight, p) >= 0.0f
                        && edge(baseRight, baseLeft, p) >= 0.0f
                        && edge(baseLeft, tip, p) >= 0.0f)
                        ++inside;
                }
            }

            setWhite(
                pixels, (y * size + x) * 4, (float) inside / (samples * samples));
        }
    }

    return {size, size, std::move(pixels)};
}

GPU::Texture makeTexture(const Graphics::Image& image)
{
    return GPU::Device::shared().makeTexture(image);
}

float distanceBetween(Graphics::Point a, Graphics::Point b)
{
    return std::hypot(a.x - b.x, a.y - b.y);
}

Graphics::Point directionOf(TouchButton button)
{
    switch (button)
    {
        case TouchButton::Left:
            return {-1.0f, 0.0f};
        case TouchButton::Right:
            return {1.0f, 0.0f};
        case TouchButton::Up:
            return {0.0f, -1.0f};
        default:
            return {0.0f, 1.0f};
    }
}
} // namespace

TouchControls::TouchControls()
    : disc(makeTexture(makeDisc(128)))
    , arrow(makeTexture(makeArrow(64)))
{
}

void TouchControls::setVisible(bool shouldBeVisible)
{
    if (shouldBeVisible == visible)
        return;

    if (!shouldBeVisible)
        releaseAll();

    visible = shouldBeVisible;
}

void TouchControls::layout(Graphics::Rect bounds, Graphics::Insets safeArea)
{
    // Sized off the short side, so a phone held sideways and a desktop window
    // get thumb-sized controls alike, within reason at either extreme.
    const auto shortSide = std::min(bounds.w, bounds.h);
    const auto margin = std::max(12.0f, shortSide * 0.05f);

    const auto left = bounds.x + safeArea.left + margin;
    const auto right = bounds.x + bounds.w - safeArea.right - margin;
    const auto bottom = bounds.y + bounds.h - safeArea.bottom - margin;

    dpadRadius = std::clamp(shortSide * 0.2f, 44.0f, 120.0f);
    dpadCentre = {left + dpadRadius, bottom - dpadRadius};

    // B low and inboard, A high and outboard, as on a pad held in two hands.
    buttonRadius = dpadRadius * 0.45f;
    aCentre = {right - buttonRadius, bottom - buttonRadius * 2.2f};
    bCentre = {aCentre.x - buttonRadius * 2.5f, bottom - buttonRadius};

    const auto startWidth = dpadRadius * 0.7f;
    const auto startHeight = startWidth * 0.5f;
    startArea = {bounds.x + bounds.w * 0.5f - startWidth * 0.5f,
                 bottom - startHeight,
                 startWidth,
                 startHeight};
}

std::optional<TouchButton>
    TouchControls::dpadDirection(Graphics::Point position) const
{
    const auto dx = position.x - dpadCentre.x;
    const auto dy = position.y - dpadCentre.y;

    if (std::hypot(dx, dy) < dpadRadius * 0.2f)
        return std::nullopt;

    // Horizontal wins unless the finger is clearly above or below: a thumb
    // holding right that drifts a little downward should not crouch.
    if (std::abs(dy) > std::abs(dx) * 1.5f)
        return dy > 0.0f ? TouchButton::Down : TouchButton::Up;

    return dx > 0.0f ? TouchButton::Right : TouchButton::Left;
}

std::optional<TouchButton> TouchControls::faceButtonAt(Graphics::Point position,
                                                       float reach) const
{
    const auto toA = distanceBetween(position, aCentre);
    const auto toB = distanceBetween(position, bCentre);

    if (std::min(toA, toB) > reach)
        return std::nullopt;

    return toA <= toB ? TouchButton::A : TouchButton::B;
}

std::optional<TouchButton> TouchControls::buttonFor(const Finger& finger,
                                                    Graphics::Point position) const
{
    switch (finger.control)
    {
        case Control::DPad:
            // Followed wherever it goes: a thumb sliding off the pad's edge
            // still means the direction it slid towards.
            return dpadDirection(position);
        case Control::Buttons:
            // Generous, so a thumb rolling from B onto A keeps a button.
            return faceButtonAt(position, buttonRadius * 1.6f);
        case Control::Start:
            return TouchButton::Start;
    }

    return std::nullopt;
}

bool TouchControls::pointerDown(int pointer, Graphics::Point position)
{
    if (!visible)
        return false;

    if (findFinger(pointer) != nullptr)
        return true;

    auto control = std::optional<Control> {};
    const auto startReach = startArea.h * 0.3f;

    if (position.x >= startArea.x - startReach
        && position.x <= startArea.x + startArea.w + startReach
        && position.y >= startArea.y - startReach
        && position.y <= startArea.y + startArea.h + startReach)
        control = Control::Start;
    else if (faceButtonAt(position, buttonRadius * 1.4f).has_value())
        control = Control::Buttons;
    else if (distanceBetween(position, dpadCentre) <= dpadRadius * 1.3f)
        control = Control::DPad;

    if (!control.has_value())
        return false;

    auto& finger = fingers.add(Finger {pointer, *control, std::nullopt});
    hold(finger, buttonFor(finger, position));
    return true;
}

bool TouchControls::pointerMoved(int pointer, Graphics::Point position)
{
    auto* finger = findFinger(pointer);

    if (finger == nullptr)
        return false;

    hold(*finger, buttonFor(*finger, position));
    return true;
}

bool TouchControls::pointerUp(int pointer)
{
    auto* finger = findFinger(pointer);

    if (finger == nullptr)
        return false;

    hold(*finger, std::nullopt);
    fingers.removeIndexesMatching([pointer](const Finger& f)
                                  { return f.pointer == pointer; });
    return true;
}

void TouchControls::releaseAll()
{
    for (auto& finger: fingers)
        hold(finger, std::nullopt);

    fingers.clear();
}

TouchControls::Finger* TouchControls::findFinger(int pointer)
{
    return fingers.findIf([pointer](const Finger& f)
                          { return f.pointer == pointer; });
}

void TouchControls::hold(Finger& finger, std::optional<TouchButton> button)
{
    if (finger.button == button)
        return;

    if (finger.button.has_value())
    {
        const auto released = *finger.button;

        if (--holds[(int) released] == 0 && onButton)
            onButton(released, false);
    }

    finger.button = button;

    if (button.has_value() && holds[(int) *button]++ == 0 && onButton)
        onButton(*button, true);
}

bool TouchControls::isHeld(TouchButton button) const
{
    return holds[(int) button] > 0;
}

Graphics::Point TouchControls::centreOf(TouchButton button) const
{
    return button == TouchButton::A ? aCentre : bCentre;
}

void TouchControls::draw(Sprites::SpriteRenderer& sprites, bool playing)
{
    if (!visible)
        return;

    drawDPad(sprites);
    drawFaceButton(sprites, TouchButton::B);
    drawFaceButton(sprites, TouchButton::A);
    drawStart(sprites, playing);
}

void TouchControls::drawDisc(Sprites::SpriteRenderer& sprites,
                             Graphics::Point centre,
                             float radius,
                             const Graphics::Color& color)
{
    sprites.drawTexture(
        disc,
        {centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f},
        false,
        false,
        color,
        smooth);
}

void TouchControls::drawArrow(Sprites::SpriteRenderer& sprites,
                              Graphics::Point centre,
                              Graphics::Point direction,
                              float size,
                              const Graphics::Color& color)
{
    // The texture points up (-v), so v runs against the direction and u
    // across it.
    const auto edgeX = Graphics::Point {-direction.y * size, direction.x * size};
    const auto edgeY = Graphics::Point {-direction.x * size, -direction.y * size};
    const auto origin = Graphics::Point {centre.x - (edgeX.x + edgeY.x) * 0.5f,
                                         centre.y - (edgeX.y + edgeY.y) * 0.5f};

    sprites.drawTextureQuad(arrow, origin, edgeX, edgeY, color, smooth);
}

void TouchControls::drawDPad(Sprites::SpriteRenderer& sprites)
{
    const auto cx = dpadCentre.x;
    const auto cy = dpadCentre.y;
    const auto width = dpadRadius * 0.62f;
    const auto half = width * 0.5f;
    const auto reach = dpadRadius * 0.9f;
    const auto arm = reach - half;

    // The area a thumb can land on, then the cross: one bar across, and the
    // vertical arms either side of it, so no part is blended twice.
    drawDisc(sprites, dpadCentre, dpadRadius, backdrop);
    sprites.fillRect({cx - reach, cy - half, reach * 2.0f, width}, idleFill);
    sprites.fillRect({cx - half, cy - reach, width, arm}, idleFill);
    sprites.fillRect({cx - half, cy + half, width, arm}, idleFill);

    const TouchButton directions[] = {
        TouchButton::Left, TouchButton::Right, TouchButton::Up, TouchButton::Down};

    for (auto direction: directions)
    {
        const auto towards = directionOf(direction);

        if (isHeld(direction))
        {
            const auto armCentre =
                Graphics::Point {cx + towards.x * (half + arm * 0.5f),
                                 cy + towards.y * (half + arm * 0.5f)};
            const auto armWidth = towards.x != 0.0f ? arm : width;
            const auto armHeight = towards.x != 0.0f ? width : arm;

            sprites.fillRect({armCentre.x - armWidth * 0.5f,
                              armCentre.y - armHeight * 0.5f,
                              armWidth,
                              armHeight},
                             heldFill);
        }

        const auto arrowCentre = Graphics::Point {cx + towards.x * reach * 0.62f,
                                                  cy + towards.y * reach * 0.62f};
        drawArrow(sprites, arrowCentre, towards, width * 0.55f, symbol);
    }
}

void TouchControls::drawFaceButton(Sprites::SpriteRenderer& sprites,
                                   TouchButton button)
{
    const auto centre = centreOf(button);
    const auto rim = std::max(2.0f, buttonRadius * 0.07f);

    drawDisc(sprites, centre, buttonRadius, border);
    drawDisc(
        sprites, centre, buttonRadius - rim, isHeld(button) ? heldFill : idleFill);

    // The game's own font, at a whole multiple of its 8px glyphs.
    const auto fontSize = std::max(8, (int) (buttonRadius * 0.8f) / 8 * 8);
    auto renderer = Renderer {sprites};

    Game::getText().draw(renderer,
                         button == TouchButton::A ? "A" : "B",
                         (int) std::lround(centre.x) - fontSize / 2,
                         (int) std::lround(centre.y) - fontSize / 2,
                         fontSize);
}

void TouchControls::drawStart(Sprites::SpriteRenderer& sprites, bool playing)
{
    const auto area = startArea;
    const auto rim = 2.0f;

    sprites.fillRect(area, border);
    sprites.fillRect(
        {area.x + rim, area.y + rim, area.w - rim * 2.0f, area.h - rim * 2.0f},
        isHeld(TouchButton::Start) ? heldFill : idleFill);

    const auto centre =
        Graphics::Point {area.x + area.w * 0.5f, area.y + area.h * 0.5f};

    if (!playing)
    {
        drawArrow(sprites, centre, {1.0f, 0.0f}, area.h * 0.55f, symbol);
        return;
    }

    // Pause: two bars.
    const auto barWidth = area.h * 0.16f;
    const auto barHeight = area.h * 0.5f;
    const auto gap = barWidth;

    sprites.fillRect({centre.x - gap * 0.5f - barWidth,
                      centre.y - barHeight * 0.5f,
                      barWidth,
                      barHeight},
                     symbol);
    sprites.fillRect(
        {centre.x + gap * 0.5f, centre.y - barHeight * 0.5f, barWidth, barHeight},
        symbol);
}
