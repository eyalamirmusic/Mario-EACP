#pragma once

#include <string>

// Mario-owned key identifiers. Letters and digits use their ASCII values
// (matching the SDLK values they replace, so persisted bindings survive);
// named keys use values above the ASCII range.
namespace GameKey
{
constexpr int None = 0;

constexpr int Space = ' ';
constexpr int Return = 0x101;
constexpr int Escape = 0x102;
constexpr int LShift = 0x103;
constexpr int RShift = 0x104;
constexpr int LCtrl = 0x105;
constexpr int RCtrl = 0x106;
constexpr int Up = 0x110;
constexpr int Down = 0x111;
constexpr int Left = 0x112;
constexpr int Right = 0x113;

std::string toString(int key);
}
