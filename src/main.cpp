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

    // Fixed size: the game draws in its native 800x448 pixel space, which is
    // 1:1 with window points (and an exact 2x on retina drawables).
    options.flags = {eacp::Graphics::WindowFlags::Titled,
                     eacp::Graphics::WindowFlags::Closable,
                     eacp::Graphics::WindowFlags::Miniaturizable};
    return options;
}
} // namespace

struct MarioApp
{
    MarioApp()
    {
        window.setContentView(view);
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
};

int main()
{
    eacp::Apps::run<MarioApp>();
    return 0;
}
