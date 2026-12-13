#pragma once

#include <eacp/GPU/GPU.h>
#include <eacp/Graphics/Graphics.h>
#include <eacp/Sprites/Sprites.h>

#include <functional>
#include <optional>

// The controls the touch overlay can hold down. What each stands for (a move,
// jump, a menu's confirm...) is GameView's call, as it is for a gamepad.
enum class TouchButton
{
    Left,
    Right,
    Up,
    Down,
    A,
    B,
    Start,
    Count
};

// On-screen controls for a device worked by a finger: a D-pad bottom left, A
// (jump) and B (run / fire) bottom right, and a small start / pause button
// bottom centre. Drawn in window points, over the stretched game image, so
// they stay the same size and crispness whatever the game is scaled to.
//
// Not a View: GameView owns it, routes its pointers here and draws it after
// the game. Every pointer (a finger's touch id, or the mouse when the overlay
// is forced on a desktop) is tracked on its own, so one thumb can hold right
// while the other holds B and taps A. A button is reported down when the
// first pointer holds it and up when the last one lets go.
class TouchControls
{
public:
    TouchControls();

    // Hiding lets go of everything held.
    void setVisible(bool shouldBeVisible);

    // Places the controls in a view of these bounds, clear of the safe area.
    void layout(eacp::Graphics::Rect bounds, eacp::Graphics::Insets safeArea);

    // A pointer coming down: true if it landed on a control, which then
    // follows it until it goes up. False (and nothing held) otherwise, or
    // while hidden.
    bool pointerDown(int pointer, eacp::Graphics::Point position);

    // Both answer whether the pointer is one the controls took.
    bool pointerMoved(int pointer, eacp::Graphics::Point position);
    bool pointerUp(int pointer);

    void releaseAll();

    // playing picks the start button's icon: pause in the game, a confirm
    // arrow in the menus, where it stands for Enter.
    void draw(eacp::Sprites::SpriteRenderer& sprites, bool playing);

    std::function<void(TouchButton button, bool down)> onButton;

private:
    enum class Control
    {
        DPad,
        Buttons,
        Start
    };

    // The control a pointer came down on, and which of its buttons it holds
    // right now: a finger slides across the D-pad's directions, and between A
    // and B, without lifting.
    struct Finger
    {
        int pointer = 0;
        Control control = Control::DPad;
        std::optional<TouchButton> button;
    };

    std::optional<TouchButton> dpadDirection(eacp::Graphics::Point position) const;
    std::optional<TouchButton> faceButtonAt(eacp::Graphics::Point position,
                                            float reach) const;
    std::optional<TouchButton> buttonFor(const Finger& finger,
                                         eacp::Graphics::Point position) const;

    void hold(Finger& finger, std::optional<TouchButton> button);
    bool isHeld(TouchButton button) const;
    Finger* findFinger(int pointer);

    void drawDPad(eacp::Sprites::SpriteRenderer& sprites);
    void drawFaceButton(eacp::Sprites::SpriteRenderer& sprites, TouchButton button);
    void drawStart(eacp::Sprites::SpriteRenderer& sprites, bool playing);
    void drawArrow(eacp::Sprites::SpriteRenderer& sprites,
                   eacp::Graphics::Point centre,
                   eacp::Graphics::Point direction,
                   float size,
                   const eacp::Graphics::Color& color);
    void drawDisc(eacp::Sprites::SpriteRenderer& sprites,
                  eacp::Graphics::Point centre,
                  float radius,
                  const eacp::Graphics::Color& color);

    eacp::Graphics::Point centreOf(TouchButton button) const;

    // White shapes, tinted as they are drawn: there is no circle or triangle
    // among the sprite renderer's primitives.
    eacp::GPU::Texture disc;
    eacp::GPU::Texture arrow;

    EA::Vector<Finger> fingers;
    int holds[(int) TouchButton::Count] = {};

    eacp::Graphics::Point dpadCentre;
    float dpadRadius = 0.0f;
    eacp::Graphics::Point aCentre;
    eacp::Graphics::Point bCentre;
    float buttonRadius = 0.0f;
    eacp::Graphics::Rect startArea;

    bool visible = false;
};
