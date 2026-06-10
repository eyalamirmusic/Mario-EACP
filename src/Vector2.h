#pragma once

class Vector2
{
public:
    Vector2();
    Vector2(int XToUse, int YToUse);
    ~Vector2();

    int getX();
    void setX(int XToUse);
    int getY();
    void setY(int YToUse);

private:
    int X, Y;
};
