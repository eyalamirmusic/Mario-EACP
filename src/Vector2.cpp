#include "Vector2.h"

/* ******************************************** */

Vector2::Vector2() {}

Vector2::Vector2(int XToUse, int YToUse)
{
    X = XToUse;
    Y = YToUse;
}

Vector2::~Vector2() {}

/* ******************************************** */

int Vector2::getX()
{
    return X;
}

void Vector2::setX(int XToUse)
{
    X = XToUse;
}

int Vector2::getY()
{
    return Y;
}

void Vector2::setY(int YToUse)
{
    Y = YToUse;
}