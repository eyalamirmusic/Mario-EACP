#pragma once

// Pixel geometry of the tile grid. The game world, sprites and collision boxes
// are all laid out on a fixed 32x32 pixel grid, so tile <-> pixel conversions
// (x * TileSize), one-tile offsets and half-tile centering (the classic
// "gameHeight - HalfTile - y * TileSize" placement) appear throughout the code.
namespace Grid
{
constexpr int TileSize = 32;     // One tile / sprite, in pixels.
constexpr int HalfTile = 16;     // TileSize / 2 -- sprite centering & y-flip offset.
} // namespace Grid
