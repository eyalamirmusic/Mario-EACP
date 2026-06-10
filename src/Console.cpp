#include "Console.h"
#include "CFG.h"
#include "Renderer.h"

void Console::draw(SDL_Renderer& renderer)
{
    if (lines.size() > 0)
    {
        auto r = Renderer {renderer};
        r.fillRect(rect, {4, 4, 4, 128});
        r.drawRect(rect, {255, 255, 255, 128});

        for (int i = lines.size() - 1, j = 0; i >= 0; i--, j++)
        {
            CCFG::getText().draw(renderer,
                                 lines[i],
                                 rect.x + rect.w - 5
                                     - CCFG::getText().getTextWidth(lines[i], 8),
                                 rect.y + rect.h - 5 - 8 * (j + 1) - 4 * j,
                                 8);
        }
    }
}

void Console::print(int value)
{
    print(std::to_string(value));
}

void Console::print(std::string text)
{
    std::string nPrint;
    for (char c: text)
    {
        if (c >= 97 && c < 123)
        {
            nPrint += c - 32;
        }
        else
        {
            nPrint += c;
        }
    }

    if (lines.size() >= max)
    {
        lines.erase(lines.begin());
    }

    lines.add(nPrint);
}