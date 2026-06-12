#pragma once

#include <cmath>

// A 2D point / vector parameterised on its coordinate type. Integer positions
// (Vector2 == Point<int>) are used for tile and UI coordinates; floating point
// positions (PointF == Point<float>) are used for the physics-driven entities
// (Minion, Player, Map scroll).
template <class T>
struct Point
{
    T x = 0;
    T y = 0;

    constexpr Point() = default;
    constexpr Point(T xToUse, T yToUse)
        : x(xToUse)
        , y(yToUse)
    {
    }

    // ----- Construct from any two arithmetic values, converting explicitly.
    //       Lets a PointF be built from integer tile coordinates (PointF{x, y}
    //       with int x/y) without tripping braced-init narrowing.
    template <class A, class B>
    constexpr Point(A xToUse, B yToUse)
        : x(static_cast<T>(xToUse))
        , y(static_cast<T>(yToUse))
    {
    }

    // ----- Convert between coordinate types, e.g. a float position to the
    //       integer pixel it draws at. Explicit so int/float never mix silently.
    template <class U>
    constexpr explicit operator Point<U>() const
    {
        return {static_cast<U>(x), static_cast<U>(y)};
    }

    // ----- Truncate to integer pixels (matches the old (int) xPos casts)
    constexpr Point<int> toInt() const { return {(int) x, (int) y}; }

    // ----- Arithmetic
    constexpr Point operator+(Point other) const
    {
        return {x + other.x, y + other.y};
    }
    constexpr Point operator-(Point other) const
    {
        return {x - other.x, y - other.y};
    }
    constexpr Point operator-() const { return {-x, -y}; }
    constexpr Point operator*(T scalar) const { return {x * scalar, y * scalar}; }

    constexpr Point& operator+=(Point other)
    {
        x += other.x;
        y += other.y;
        return *this;
    }

    constexpr Point& operator-=(Point other)
    {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    constexpr bool operator==(Point other) const
    {
        return x == other.x && y == other.y;
    }

    constexpr bool operator!=(Point other) const { return !(*this == other); }

    // ----- Helpers
    constexpr Point translated(T dX, T dY) const { return {x + dX, y + dY}; }
    constexpr Point withX(T newX) const { return {newX, y}; }
    constexpr Point withY(T newY) const { return {x, newY}; }

    constexpr T manhattanTo(Point other) const
    {
        return abs(x - other.x) + abs(y - other.y);
    }

    constexpr T distanceSquaredTo(Point other) const
    {
        const T dX = x - other.x;
        const T dY = y - other.y;
        return dX * dX + dY * dY;
    }

    double distanceTo(Point other) const
    {
        return std::sqrt((double) distanceSquaredTo(other));
    }

private:
    static constexpr T abs(T value) { return value < 0 ? -value : value; }
};

using Vector2 = Point<int>;
using PointF = Point<float>;
