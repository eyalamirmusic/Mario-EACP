#pragma once

#include "Core.h"
#include "TouchControls.h"

#include <eacp/GPU/GPU.h>
#include <eacp/Graphics/Graphics.h>
#include <eacp/Sprites/Sprites.h>

#include <cstdint>
#include <map>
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

    // Keys and gamepads come from this, polled once a frame in update(). Set by
    // the app once the window (which it depends on) exists; until then no
    // input is read.
    void setInput(eacp::Graphics::GameInput* inputToUse);

    void mouseDown(const eacp::Graphics::MouseEvent& event) override;
    void mouseUp(const eacp::Graphics::MouseEvent& event) override;
    void mouseMoved(const eacp::Graphics::MouseEvent& event) override;
    void mouseDragged(const eacp::Graphics::MouseEvent& event) override;

    // Fingers, taken only while the touch controls are showing: each goes to
    // the control it lands on. One that lands on none is ignored.
    void touchBegan(const eacp::Graphics::TouchEvent& event) override;
    void touchMoved(const eacp::Graphics::TouchEvent& event) override;
    void touchEnded(const eacp::Graphics::TouchEvent& event) override;

    void onFocusLost();

private:
    // A physical control that can hold a key down: a keyboard key, a gamepad
    // button, or one direction of a gamepad's left stick.
    using Source = std::int64_t;

    enum class StickDirection
    {
        Left,
        Right,
        Up,
        Down
    };

    // Feeds the frame's key and gamepad events, in arrival order, to the core.
    void dispatchKeys();

    void dispatchGamepadButton(const eacp::Graphics::InputEvent& event);
    void dispatchSticks(const eacp::Graphics::GameInputFrame& frame);

    // The key a gamepad control stands in for right now, which depends on
    // whether a menu or the player is listening. unboundKey for none.
    uint16_t keyForGamepadButton(eacp::Graphics::GamepadButton button);
    uint16_t keyForDirection(StickDirection direction);

    // A source pressing or releasing the key it stands for. The core sees a
    // key go down when the first source holds it and up when the last one
    // lets go, so a gamepad and the keyboard on the same action never cut each
    // other off. The key is captured at press, so a release always lets go of
    // what its press held, even if the menu or a binding changed in between.
    void sourceDown(Source source, uint16_t key, bool canRebind);
    void sourceUp(Source source);

    // The on-screen controls, as a gamepad of their own: the same moves, jump
    // and confirm, except that B backs out of a menu (no pad button does).
    uint16_t keyForTouchButton(TouchButton button);
    void touchButton(TouchButton button, bool down);

    static Source gamepadSource(int gamepad, int control);
    static Source stickSource(int gamepad, StickDirection direction);

    // Negative, apart from every key's and every pad's.
    static Source touchSource(TouchButton button);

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

    // Source -> the key it holds down, and key -> how many sources hold it.
    std::map<Source, uint16_t> heldSources;
    std::map<uint16_t, int> keyHolds;

    TouchControls touchControls;

    double accumulator = 0.0;
};
