#pragma once

// Level visual theme (the value stored in Map::levelType). It selects which
// palette/sprite variant terrain and themed enemies use, and is read all over
// the level-building code. Only the themes that the shared selection logic and
// the spawn loaders refer to by name are listed here; the remaining values
// (4..7) are additional palette variants used directly by the struct* builders.
namespace Theme
{
constexpr int Inherit = -1; // "use the level's current theme" (spawn-helper default)

constexpr int Overworld = 0;
constexpr int Underground = 1;
constexpr int Underwater = 2;
constexpr int Castle = 3;
constexpr int OverworldNight = 4; // overworld sprite set with a dark background

// ----- The recurring "is this an overworld-palette theme?" test. Overworld and
//       OverworldNight share the same themed enemy/block sprites, so the choice
//       between an overworld ID and the alternatives keys off this single test.
constexpr bool isOverworld(int theme)
{
    return theme == Overworld || theme == OverworldNight;
}
} // namespace Theme
