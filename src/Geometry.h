#pragma once

#include "Vector2.h"

struct Rect
{
    int x = 0, y = 0, w = 0, h = 0;

    constexpr int left() const { return x; }
    constexpr int right() const { return x + w; }
    constexpr int top() const { return y; }
    constexpr int bottom() const { return y + h; }

    constexpr int centerX() const { return x + w / 2; }
    constexpr int centerY() const { return y + h / 2; }
    constexpr Vector2 center() const { return {centerX(), centerY()}; }

    // ----- Edges count as inside; the game's collision checks are inclusive
    constexpr bool containsX(int pX) const { return pX >= left() && pX <= right(); }
    constexpr bool containsY(int pY) const { return pY >= top() && pY <= bottom(); }

    constexpr bool contains(Vector2 p) const
    {
        return containsX(p.x) && containsY(p.y);
    }

    constexpr bool overlapsX(const Rect& other) const
    {
        return left() <= other.right() && other.left() <= right();
    }

    constexpr bool overlapsY(const Rect& other) const
    {
        return top() <= other.bottom() && other.top() <= bottom();
    }

    constexpr bool intersects(const Rect& other) const
    {
        return overlapsX(other) && overlapsY(other);
    }

    constexpr Rect translated(int dX, int dY) const { return {x + dX, y + dY, w, h}; }
};

struct Color
{
    int r = 255, g = 255, b = 255, a = 255;
};

// ----- Named, fully-opaque colours. (Color is a type, so the namespace is plural.)
namespace Colors
{
constexpr Color White = {255, 255, 255, 255};
constexpr Color Black = {0, 0, 0, 255};
} // namespace Colors
