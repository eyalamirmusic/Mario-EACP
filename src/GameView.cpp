#include "GameView.h"
#include "CFG.h"

#include <algorithm>
#include <vector>

using namespace eacp;

namespace
{
namespace KeyCode = Graphics::KeyCode;

// A stick direction counts as held once it passes stickPress and lets go only
// once it falls back under stickRelease: the gap keeps a stick resting near
// the threshold from chattering, so one push is one press.
constexpr float stickPress = 0.4f;
constexpr float stickRelease = 0.25f;

// Stick directions sit above the gamepad buttons in a pad's control numbers.
constexpr int stickControlBase = 32;

// Each gamepad's sources sit above every keyboard key's.
constexpr int gamepadSourceShift = 16;

float stickAmount(Graphics::Point stick, int direction)
{
    switch (direction)
    {
        case 0:
            return -stick.x;
        case 1:
            return stick.x;
        case 2:
            return stick.y;
        default:
            return -stick.y;
    }
}
} // namespace

GameView::GameView()
{
    auto& state = Game::getGameState();
    setSampleCount(1);

    const auto gameSize =
        Graphics::Point {(float) state.gameWidth, (float) state.gameHeight};

    auto descriptor = GPU::TextureDescriptor {};
    descriptor.width = state.gameWidth;
    descriptor.height = state.gameHeight;
    descriptor.format = GPU::TextureFormat::RGBA8Unorm;

    // What makes it a thing a pass can draw into rather than only sample.
    descriptor.renderTarget = true;

    gameTarget.emplace(GPU::Device::shared().makeTexture(descriptor));

    // Writes into gameTarget, so its pipelines have to be built for that
    // texture's format and not for the window's drawable.
    sprites.emplace(gameSize, sampleCount(), GPU::pixelFormatFor(descriptor.format));

    auto renderer = Renderer {*sprites};
    core.emplace(renderer);

    setHandlesMouseEvents(true);
    setContinuous(true);
}

Graphics::Rect GameView::gameArea() const
{
    // The whole window: the aspect ratio is locked there (see main.cpp), so
    // filling it is already a uniform scale and there is nothing to fit or
    // centre. Left as its own function because the mouse mapping below has to
    // agree with it.
    return getLocalBounds();
}

Graphics::Point GameView::toGameSpace(Graphics::Point windowPoint) const
{
    const auto area = gameArea();
    auto& state = Game::getGameState();

    if (area.w <= 0.0f || area.h <= 0.0f)
        return windowPoint;

    return {(windowPoint.x - area.x) * (float) state.gameWidth / area.w,
            (windowPoint.y - area.y) * (float) state.gameHeight / area.h};
}

void GameView::setInput(Graphics::GameInput* inputToUse)
{
    input = inputToUse;
}

void GameView::dispatchKeys()
{
    if (input == nullptr)
        return;

    // Exactly one snapshot per frame: it drains everything since the last.
    const auto& frame = input->snapshot();

    // The ordered event list rather than isDown/wasPressed per key: CCore is
    // edge-driven and order-sensitive (firstDir resolves A/D by which was
    // pressed first, and jump/run/squat latch on the down edge), so it gets
    // the edges as they happened. A press and release inside one frame still
    // reaches it as a down then an up, so a quick tap still jumps once.
    for (const auto& event: frame.events())
    {
        if (event.type == Graphics::InputEventType::KeyDown)
            sourceDown(event.code, event.code, true);
        else if (event.type == Graphics::InputEventType::KeyUp)
            sourceUp(event.code);
        else if (event.type == Graphics::InputEventType::GamepadDown
                 || event.type == Graphics::InputEventType::GamepadUp)
            dispatchGamepadButton(event);
    }

    // Sticks are state, not events: read once the buttons are in.
    dispatchSticks(frame);
}

GameView::Source GameView::gamepadSource(int gamepad, int control)
{
    return ((Source) gamepad + 1) << gamepadSourceShift | control;
}

GameView::Source GameView::stickSource(int gamepad, StickDirection direction)
{
    return gamepadSource(gamepad, stickControlBase + (int) direction);
}

void GameView::sourceDown(Source source, uint16_t key, bool canRebind)
{
    if (key == unboundKey || heldSources.contains(source))
        return;

    heldSources[source] = key;

    if (++keyHolds[key] == 1)
        core->onKeyDown(key, canRebind);
}

void GameView::sourceUp(Source source)
{
    const auto held = heldSources.find(source);

    if (held == heldSources.end())
        return;

    const auto key = held->second;
    heldSources.erase(held);

    if (--keyHolds[key] == 0)
    {
        keyHolds.erase(key);
        core->onKeyUp(key);
    }
}

uint16_t GameView::keyForDirection(StickDirection direction)
{
    auto& state = Game::getGameState();
    const auto playing = core->inGameplayView();

    switch (direction)
    {
        case StickDirection::Left:
            return playing ? state.keyIDA : KeyCode::LeftArrow;
        case StickDirection::Right:
            return playing ? state.keyIDD : KeyCode::RightArrow;
        case StickDirection::Down:
            return playing ? state.keyIDS : KeyCode::DownArrow;
        case StickDirection::Up:
            return KeyCode::UpArrow;
    }

    return unboundKey;
}

// Fixed, by position: South (A on an Xbox pad) jumps and confirms, West runs,
// Start pauses or confirms, Back backs out, and the D-pad moves like the stick.
uint16_t GameView::keyForGamepadButton(Graphics::GamepadButton button)
{
    using Graphics::GamepadButton;

    auto& state = Game::getGameState();
    const auto playing = core->inGameplayView();

    switch (button)
    {
        case GamepadButton::South:
            return playing ? state.keyIDSpace : KeyCode::Return;
        case GamepadButton::West:
            return playing ? state.keyIDShift : unboundKey;
        case GamepadButton::Start:
            return playing ? KeyCode::Escape : KeyCode::Return;
        case GamepadButton::Back:
            return KeyCode::Escape;
        case GamepadButton::DpadLeft:
            return keyForDirection(StickDirection::Left);
        case GamepadButton::DpadRight:
            return keyForDirection(StickDirection::Right);
        case GamepadButton::DpadUp:
            return keyForDirection(StickDirection::Up);
        case GamepadButton::DpadDown:
            return keyForDirection(StickDirection::Down);
        default:
            return unboundKey;
    }
}

void GameView::dispatchGamepadButton(const Graphics::InputEvent& event)
{
    const auto source = gamepadSource(event.gamepad, event.code);

    // Not rebindable: a pad button standing in for a key must not become that
    // key's binding in the options menu.
    if (event.type == Graphics::InputEventType::GamepadDown)
        sourceDown(
            source, keyForGamepadButton((Graphics::GamepadButton) event.code), false);
    else
        sourceUp(source);
}

void GameView::dispatchSticks(const Graphics::GameInputFrame& frame)
{
    const auto& pads = frame.gamepads();

    for (const auto& pad: pads)
    {
        const auto stick = pad.leftStick();

        for (int i = 0; i < 4; ++i)
        {
            const auto direction = (StickDirection) i;
            const auto source = stickSource(pad.id(), direction);
            const auto amount = stickAmount(stick, i);
            const auto held = heldSources.contains(source);

            if (!held && amount >= stickPress)
                sourceDown(source, keyForDirection(direction), false);
            else if (held && amount < stickRelease)
                sourceUp(source);
        }
    }

    // A pad that disconnected is gone from the frame (its buttons were
    // released as events); let go of whatever its stick held.
    auto gone = std::vector<Source> {};

    for (const auto& [source, key]: heldSources)
    {
        const auto gamepad = (int) (source >> gamepadSourceShift) - 1;
        const auto control = (int) (source & ((1 << gamepadSourceShift) - 1));

        if (gamepad < 0 || control < stickControlBase)
            continue;

        const auto connected = std::any_of(pads.begin(),
                                           pads.end(),
                                           [gamepad](const auto& pad)
                                           { return pad.id() == gamepad; });

        if (!connected)
            gone.push_back(source);
    }

    for (const auto source: gone)
        sourceUp(source);
}

void GameView::update(Threads::FrameTime time)
{
    dispatchKeys();

    constexpr auto step = 1.0 / 60.0;
    accumulator += time.delta;

    while (accumulator >= step)
    {
        core->tick();
        accumulator -= step;
    }

    if (CCore::quitGame)
    {
        Apps::quit();
    }
}

void GameView::drawGame(GPU::Frame& frame)
{
    const auto bg = Game::getMM().getBackgroundColor();

    auto pass = frame.beginPass(*gameTarget,
                                {Graphics::Color {(float) bg.r / 255.0f,
                                                  (float) bg.g / 255.0f,
                                                  (float) bg.b / 255.0f}});

    sprites->begin(pass);

    auto renderer = Renderer {*sprites};
    core->draw(renderer);
}

void GameView::presentGame(GPU::Frame& frame)
{
    const auto bounds = getLocalBounds();

    if (screen.has_value())
        screen->setLogicalSize({bounds.w, bounds.h});
    else
        screen.emplace(Graphics::Point {bounds.w, bounds.h}, sampleCount());

    // The clear never actually shows - the game covers every pixel - but a
    // window is briefly its background colour before the first frame lands, and
    // black is the least conspicuous thing to flash.
    auto pass = frame.beginPass({Graphics::Color::black()});

    screen->begin(pass);

    // Nearest, the default: pixel art magnified with a linear filter goes soft,
    // and softness is the one thing this art cannot survive. The cost is that a
    // fractional scale makes some source pixels a row wider than others - the
    // usual bargain, and the reason the window offers whole multiples of the
    // native size as the sizes to prefer.
    screen->drawTexture(*gameTarget, gameArea());
}

void GameView::render(GPU::Frame& frame)
{
    // Two passes on one frame, in order: the second samples what the first
    // wrote, which is legal on a single frame and needs no fence between them.
    drawGame(frame);
    presentGame(frame);
}

void GameView::mouseDown(const Graphics::MouseEvent& event)
{
    const auto pos = toGameSpace(event.pos);
    core->onMouseMove((int) pos.x, (int) pos.y);
    core->onMouseButton(event.button == Graphics::MouseButton::Right ? 1 : 0, true);
}

void GameView::mouseUp(const Graphics::MouseEvent& event)
{
    const auto pos = toGameSpace(event.pos);
    core->onMouseMove((int) pos.x, (int) pos.y);
    core->onMouseButton(event.button == Graphics::MouseButton::Right ? 1 : 0, false);
}

void GameView::mouseMoved(const Graphics::MouseEvent& event)
{
    const auto pos = toGameSpace(event.pos);
    core->onMouseMove((int) pos.x, (int) pos.y);
}

void GameView::mouseDragged(const Graphics::MouseEvent& event)
{
    const auto pos = toGameSpace(event.pos);
    core->onMouseMove((int) pos.x, (int) pos.y);
}

void GameView::onFocusLost()
{
    core->onFocusLost();
}
