#pragma once

#include "Core.h"

#include <eacp/GPU/GPU.h>
#include <eacp/Graphics/Graphics.h>
#include <eacp/Sprites/Sprites.h>

#include <optional>

// The game as an EACP view: a continuous GPUView whose update() runs fixed
// 60Hz logic ticks (so game speed is display-rate independent) and whose
// render() draws the frame through the SpriteRenderer.
class GameView final : public eacp::GPU::GPUView
{
public:
    GameView();

    void update(eacp::Threads::FrameTime time) override;
    void render(eacp::GPU::Frame& frame) override;

    void keyDown(const eacp::Graphics::KeyEvent& event) override;
    void keyUp(const eacp::Graphics::KeyEvent& event) override;
    void mouseDown(const eacp::Graphics::MouseEvent& event) override;
    void mouseUp(const eacp::Graphics::MouseEvent& event) override;
    void mouseMoved(const eacp::Graphics::MouseEvent& event) override;
    void mouseDragged(const eacp::Graphics::MouseEvent& event) override;

    void onFocusLost();

private:
    // Modifier keys never arrive as key events on macOS (no flagsChanged
    // handling in EACP yet), so their edges are synthesized once per frame
    // from polled keyboard state and fed through the same key handlers.
    void pollModifierEdges();

    std::optional<eacp::Sprites::SpriteRenderer> sprites;
    std::optional<CCore> core;

    double accumulator = 0.0;
    bool shiftDown = false, ctrlDown = false;
};
