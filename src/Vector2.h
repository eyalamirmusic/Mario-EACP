#pragma once

class Vector2
{
public:
    Vector2() = default;
    Vector2(int XToUse, int YToUse);

    int getX();
    void setX(int XToUse);
    int getY();
    void setY(int YToUse);

private:
    int X, Y;
};
