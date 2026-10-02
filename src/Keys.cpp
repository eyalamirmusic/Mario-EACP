#include "Keys.h"

#include <cstdio>

namespace
{
using namespace eacp::Graphics;

struct NamedKey
{
    uint16_t code;
    const char* name;
};

// KeyCode values are physical key positions, not characters, so letters and
// digits cannot be derived arithmetically and are listed like everything else.
constexpr NamedKey namedKeys[] = {
    {KeyCode::A, "A"},
    {KeyCode::B, "B"},
    {KeyCode::C, "C"},
    {KeyCode::D, "D"},
    {KeyCode::E, "E"},
    {KeyCode::F, "F"},
    {KeyCode::G, "G"},
    {KeyCode::H, "H"},
    {KeyCode::I, "I"},
    {KeyCode::J, "J"},
    {KeyCode::K, "K"},
    {KeyCode::L, "L"},
    {KeyCode::M, "M"},
    {KeyCode::N, "N"},
    {KeyCode::O, "O"},
    {KeyCode::P, "P"},
    {KeyCode::Q, "Q"},
    {KeyCode::R, "R"},
    {KeyCode::S, "S"},
    {KeyCode::T, "T"},
    {KeyCode::U, "U"},
    {KeyCode::V, "V"},
    {KeyCode::W, "W"},
    {KeyCode::X, "X"},
    {KeyCode::Y, "Y"},
    {KeyCode::Z, "Z"},
    {KeyCode::Num0, "0"},
    {KeyCode::Num1, "1"},
    {KeyCode::Num2, "2"},
    {KeyCode::Num3, "3"},
    {KeyCode::Num4, "4"},
    {KeyCode::Num5, "5"},
    {KeyCode::Num6, "6"},
    {KeyCode::Num7, "7"},
    {KeyCode::Num8, "8"},
    {KeyCode::Num9, "9"},
    {KeyCode::Space, "SPACE"},
    {KeyCode::Return, "RETURN"},
    {KeyCode::Escape, "ESCAPE"},
    {KeyCode::Tab, "TAB"},
    {KeyCode::UpArrow, "UP"},
    {KeyCode::DownArrow, "DOWN"},
    {KeyCode::LeftArrow, "LEFT"},
    {KeyCode::RightArrow, "RIGHT"},
    {KeyCode::Shift, "LSHIFT"},
    {KeyCode::RightShift, "RSHIFT"},
    {KeyCode::Control, "LCTRL"},
    {KeyCode::RightControl, "RCTRL"},
    {KeyCode::Option, "LALT"},
    {KeyCode::RightOption, "RALT"},
    {KeyCode::Command, "LCMD"},
    {KeyCode::RightCommand, "RCMD"},
    {KeyCode::Unknown, "NONE"},
};
} // namespace

std::string keyName(uint16_t keyCode)
{
    for (const auto& key: namedKeys)
    {
        if (key.code == keyCode)
            return key.name;
    }

    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "KEY 0x%02X", (unsigned) keyCode);
    return buffer;
}
