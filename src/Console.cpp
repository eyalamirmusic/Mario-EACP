#include "Console.h"
#include "CFG.h"

/* ******************************************** */

void Console::Draw(SDL_Renderer& renderer)
{
    if (lines.size() > 0)
    {
        SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(&renderer, 4, 4, 4, 128);
        SDL_RenderFillRect(&renderer, &rect);
        SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 128);
        SDL_RenderDrawRect(&renderer, &rect);
        SDL_SetRenderDrawColor(&renderer, 255, 255, 255, 255);

        for (int i = lines.size() - 1, j = 0; i >= 0; i--, j++)
        {
            CCFG::getText().Draw(renderer,
                                 lines[i],
                                 rect.x + rect.w - 5
                                     - CCFG::getText().getTextWidth(lines[i], 8),
                                 rect.y + rect.h - 5 - 8 * (j + 1) - 4 * j,
                                 8);
        }

        SDL_SetRenderDrawBlendMode(&renderer, SDL_BLENDMODE_NONE);
    }
}

/* ******************************************** */

void Console::print(int value)
{
    print(std::to_string(value));
}

void Console::print(std::string text)
{
    std::string nPrint;
    for (unsigned int i = 0; i < text.size(); i++)
    {
        if (text[i] >= 97 && text[i] < 123)
        {
            nPrint += text[i] - 32;
        }
        else
        {
            nPrint += text[i];
        }
    }

    if (lines.size() >= max)
    {
        lines.erase(lines.begin());
    }

    lines.push_back(nPrint);
}