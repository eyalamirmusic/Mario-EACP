#include "GameView.h"
#include "CFG.h"
#include "Keys.h"

using namespace eacp;

namespace
{
// Boundary between EACP key events and Mario-owned GameKey values
int translateKey(const Graphics::KeyEvent& event)
{
    const auto& chars = event.charactersIgnoringModifiers;

    if (chars.size() == 1)
    {
        const char c = chars[0];

        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
        {
            return c;
        }

        if (c >= 'A' && c <= 'Z')
        {
            return c - 'A' + 'a';
        }
    }

    switch (event.keyCode)
    {
        case Graphics::KeyCode::Return:
            return GameKey::Return;
        case Graphics::KeyCode::Escape:
            return GameKey::Escape;
        case Graphics::KeyCode::Space:
            return GameKey::Space;
        case Graphics::KeyCode::UpArrow:
            return GameKey::Up;
        case Graphics::KeyCode::DownArrow:
            return GameKey::Down;
        case Graphics::KeyCode::LeftArrow:
            return GameKey::Left;
        case Graphics::KeyCode::RightArrow:
            return GameKey::Right;
        default:
            return GameKey::None;
    }
}
} // namespace

GameView::GameView()
{
    auto& state = Game::getGameState();
    setSampleCount(1);
    sprites.emplace(
        Graphics::Point {(float) state.gameWidth, (float) state.gameHeight},
        sampleCount());

    auto renderer = Renderer {*sprites};
    core.emplace(renderer);

    setHandlesMouseEvents(true);
    setContinuous(true);
}

void GameView::pollModifierEdges()
{
    const auto modifiers = Graphics::Keyboard::getModifiers();

    if (modifiers.shift != shiftDown)
    {
        shiftDown = modifiers.shift;
        shiftDown ? core->onKeyDown(GameKey::LShift)
                  : core->onKeyUp(GameKey::LShift);
    }

    if (modifiers.control != ctrlDown)
    {
        ctrlDown = modifiers.control;
        ctrlDown ? core->onKeyDown(GameKey::LCtrl) : core->onKeyUp(GameKey::LCtrl);
    }
}

void GameView::update(Threads::FrameTime time)
{
    pollModifierEdges();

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

void GameView::render(GPU::Frame& frame)
{
    const auto bg = Game::getMM().getBackgroundColor();
    auto pass = frame.beginPass({Graphics::Color {
        (float) bg.r / 255.0f, (float) bg.g / 255.0f, (float) bg.b / 255.0f}});

    sprites->begin(pass);

    auto renderer = Renderer {*sprites};
    core->draw(renderer);
}

void GameView::keyDown(const Graphics::KeyEvent& event)
{
    core->onKeyDown(translateKey(event));
}

void GameView::keyUp(const Graphics::KeyEvent& event)
{
    core->onKeyUp(translateKey(event));
}

void GameView::mouseDown(const Graphics::MouseEvent& event)
{
    core->onMouseMove((int) event.pos.x, (int) event.pos.y);
    core->onMouseButton(event.button == Graphics::MouseButton::Right ? 1 : 0, true);
}

void GameView::mouseUp(const Graphics::MouseEvent& event)
{
    core->onMouseMove((int) event.pos.x, (int) event.pos.y);
    core->onMouseButton(event.button == Graphics::MouseButton::Right ? 1 : 0, false);
}

void GameView::mouseMoved(const Graphics::MouseEvent& event)
{
    core->onMouseMove((int) event.pos.x, (int) event.pos.y);
}

void GameView::mouseDragged(const Graphics::MouseEvent& event)
{
    core->onMouseMove((int) event.pos.x, (int) event.pos.y);
}

void GameView::onFocusLost()
{
    core->onFocusLost();
}
