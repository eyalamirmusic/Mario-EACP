#include "Gpu/GameTexture.h"
#include "Renderer.h"

#include <eacp/GPU/GPU.h>
#include <eacp/Graphics/Graphics.h>
#include <eacp/Sprites/Sprites.h>

#include <optional>

// Eyeball testbed for the EACP sprite renderer while the game still runs on
// SDL: game sprites (magenta colorkey must be transparent), flipped pairs,
// tinted font glyph crops, translucent fills/outlines and grid lines, all in
// the game's 800x448 pixel space.
struct DemoView final : eacp::GPU::GPUView
{
    DemoView()
    {
        setSampleCount(1);
        sprites.emplace(eacp::Graphics::Point {800, 448}, sampleCount());
    }

    void render(eacp::GPU::Frame& frame) override
    {
        auto pass = frame.beginPass(
            {eacp::Graphics::Color {93 / 255.0f, 148 / 255.0f, 252 / 255.0f}});
        sprites->begin(pass);

        Renderer renderer {*sprites};

        // The logo, plain
        renderer.drawTexture(logo, {80, 16, 352, 88}, false, false);

        // A sprite and its flips (colorkey check: no magenta background)
        renderer.drawTexture(mario, {100, 150, 64, 64}, false, false);
        renderer.drawTexture(mario, {180, 150, 64, 64}, true, false);
        renderer.drawTexture(mario, {260, 150, 64, 64}, false, true);
        renderer.drawTexture(mario, {340, 150, 64, 64}, true, true);

        // Tinted glyph crops from the font sheet (Text-style rendering)
        for (int i = 0; i < 8; i++)
        {
            const auto crop = Rect {8 * (i + 1), 0, 8, 8};
            const auto tint = Color {255 - i * 30, 90 + i * 20, 90, 255};
            renderer.drawTexture(font, crop, {100 + 36 * i, 250, 32, 32}, tint);
        }

        // Translucent overlay with a translucent outline over the sprites
        renderer.fillRect({60, 120, 380, 200}, {4, 4, 4, 128});
        renderer.drawRect({60, 120, 380, 200}, {255, 255, 255, 235});

        // Editor-style translucent grid
        for (int i = 0; i < 800 / 32 + 1; i++)
        {
            renderer.drawLineV(32 * i, 0, 448, {255, 255, 255, 128});
        }

        for (int i = 0; i < 448 / 32 + 1; i++)
        {
            renderer.drawLineH(0, 32 * i, 800, {255, 255, 255, 128});
        }
    }

    std::optional<eacp::Sprites::SpriteRenderer> sprites;
    GameTexture logo {"super_mario_bros"};
    GameTexture mario {"mario/mario_move0"};
    GameTexture font {"font"};
};

namespace
{
eacp::Graphics::WindowOptions demoWindowOptions()
{
    auto options = eacp::Graphics::WindowOptions {};
    options.width = 800;
    options.height = 448;
    options.title = "Mario EACP Renderer Demo";
    options.flags = {eacp::Graphics::WindowFlags::Titled,
                     eacp::Graphics::WindowFlags::Closable,
                     eacp::Graphics::WindowFlags::Miniaturizable};
    return options;
}
} // namespace

struct DemoApp
{
    DemoApp() { window.setContentView(view); }

    DemoView view;
    eacp::Graphics::Window window {demoWindowOptions()};
};

int main()
{
    eacp::Apps::run<DemoApp>();
    return 0;
}
