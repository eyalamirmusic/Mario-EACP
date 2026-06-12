#include "Keys.h"

std::string GameKey::toString(int key)
{
    if ((key >= 97 && key <= 122) || (key >= 48 && key <= 57))
    {
        return std::string(1, (char) ('0' + (key - 32) - 48));
    }

    switch (key)
    {
        case Escape:
            return "ESCAPE";
        case Space:
            return "SPACE";
        case LShift:
            return "LSHIFT";
        case RShift:
            return "RSHIFT";
        case Up:
            return "UP";
        case Down:
            return "DOWN";
        case Right:
            return "RIGHT";
        case Left:
            return "LEFT";
        case LCtrl:
            return "LCTRL";
        case RCtrl:
            return "RCTRL";
        default:
            return "NONE";
    }
}
