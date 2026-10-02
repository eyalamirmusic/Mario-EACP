#include "CFG.h"
#include "GameView.h"

namespace
{
eacp::Graphics::WindowOptions gameWindowOptions()
{
    auto& state = Game::getGameState();
    auto options = eacp::Graphics::WindowOptions {};
    options.width = state.gameWidth;
    options.height = state.gameHeight;
    options.title = "uMario - www.LukaszJakowski.pl";

    // Resizable, but only into the game's own shape. The game fills the window
    // edge to edge (see GameView), which is only free of distortion while the
    // window keeps 800:448 - so the window is what holds the ratio, and no
    // letterboxing is needed anywhere.
    options.aspectRatio =
        eacp::Graphics::Point {(float) state.gameWidth, (float) state.gameHeight};

    // Never below 1:1, where the native image would start losing pixels.
    options.minWidth = state.gameWidth;
    options.minHeight = state.gameHeight;

    options.flags = {eacp::Graphics::WindowFlags::Titled,
                     eacp::Graphics::WindowFlags::Closable,
                     eacp::Graphics::WindowFlags::Miniaturizable,
                     eacp::Graphics::WindowFlags::Resizable};
    return options;
}
} // namespace

struct MarioApp
{
    MarioApp()
    {
        window.setContentView(view);
        view.setInput(&input);
        window.events.onActivationChanged = [this](bool isKey)
        {
            if (!isKey)
            {
                view.onFocusLost();
            }
        };

        view.focus();
    }

    GameView view;
    eacp::Graphics::Window window {gameWindowOptions()};

    // After the window, which it listens on and which must outlive it.
    eacp::Graphics::GameInput input {window};
};

int main()
{
    eacp::Apps::run<MarioApp>();
    return 0;
}
