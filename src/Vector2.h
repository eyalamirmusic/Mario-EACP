#pragma once

struct Vector2
{
    int x = 0, y = 0;

    constexpr Vector2() = default;
    constexpr Vector2(int xToUse, int yToUse) : x(xToUse), y(yToUse) {}

    constexpr Vector2 operator+(Vector2 other) const
    {
        return {x + other.x, y + other.y};
    }

    constexpr Vector2 operator-(Vector2 other) const
    {
        return {x - other.x, y - other.y};
    }

    constexpr Vector2& operator+=(Vector2 other)
    {
        x += other.x;
        y += other.y;
        return *this;
    }

    constexpr Vector2& operator-=(Vector2 other)
    {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    constexpr bool operator==(Vector2 other) const
    {
        return x == other.x && y == other.y;
    }

    constexpr bool operator!=(Vector2 other) const { return !(*this == other); }
};
