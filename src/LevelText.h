#pragma once

#include "Point.h"
#include <string>

class LevelText
{
public:
    LevelText(Vector2 posToUse, std::string textToUse);

    std::string getText();
    void setText(std::string textToUse);

    Vector2 getPos() const { return pos; }
    void setPos(Vector2 posToUse) { pos = posToUse; }

private:
    Vector2 pos;

    std::string text;
};
