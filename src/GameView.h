#pragma once

#include "Core.h"

#include <eacp/GPU/GPU.h>
#include <eacp/Graphics/Graphics.h>
#include <eacp/Sprites/Sprites.h>

#include <optional>

// The game as an EACP view: a continuous GPUView whose update() runs fixed
// 60Hz logic ticks (so game speed is display-rate independent) and whose
// render() draws the frame through the SpriteRenderer.
//
// The frame is drawn twice over. The game itself always renders into an 800x448
// texture - its native pixel grid, whatever the window is doing - and that
// texture is then stretched over the whole window. The window's aspect ratio is
// locked to 800:448 (see main.cpp), so filling it is a uniform scale and nothing
// is distorted or letterboxed.
//
// Rendering into a texture first rather than drawing straight into the window is
// what keeps the pixel art intact at a fractional scale. Drawn directly, every
// sprite and tile would be scaled on its own and land on fractional pixel
// boundaries, and neighbouring tiles would disagree about where the boundary
// between them fell - hairline seams and doubled columns along a floor that is
// meant to be continuous. Composed at native size first, the game is exact, and
// the one scale that follows is applied to the finished image as a whole.
class GameView final : public eacp::GPU::GPUView
{
public:
    GameView();

    void update(eacp::Threads::FrameTime time) override;
    void render(eacp::GPU::Frame& frame) override;

    // Keys come from this, polled once a frame in update(). Set by the app once
    // the window (which it depends on) exists; until then no keys are read.
    void setInput(eacp::Graphics::GameInput* inputToUse);

    void mouseDown(const eacp::Graphics::MouseEvent& event) override;
    void mouseUp(const eacp::Graphics::MouseEvent& event) override;
    void mouseMoved(const eacp::Graphics::MouseEvent& event) override;
    void mouseDragged(const eacp::Graphics::MouseEvent& event) override;

    void onFocusLost();

private:
    // Feeds the frame's key events, in arrival order, to the core.
    void dispatchKeys();

    // Where the game's 800x448 image sits in the window - all of it, given the
    // locked aspect ratio.
    eacp::Graphics::Rect gameArea() const;

    // Window point -> game pixel. The game reasons entirely in its own 800x448
    // space, so a click has to be carried back into it rather than the other way
    // round.
    eacp::Graphics::Point toGameSpace(eacp::Graphics::Point windowPoint) const;

    void drawGame(eacp::GPU::Frame& frame);
    void presentGame(eacp::GPU::Frame& frame);

    // The game's own pixel grid, rendered into and then sampled. Fixed size: it
    // is the native resolution, and the window scales it rather than changing
    // it.
    std::optional<eacp::GPU::Texture> gameTarget;

    // Draws the game, in game pixels, into gameTarget.
    std::optional<eacp::Sprites::SpriteRenderer> sprites;

    // Draws gameTarget, in window points, into the drawable. Separate because
    // the two work in different spaces and write different pixel formats.
    std::optional<eacp::Sprites::SpriteRenderer> screen;

    std::optional<CCore> core;

    eacp::Graphics::GameInput* input = nullptr;

    double accumulator = 0.0;
};
