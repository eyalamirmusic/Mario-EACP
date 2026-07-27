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
