#pragma once

#include <string>

class LevelText
{
public:
    LevelText(int xPosToUse, int yPosToUse, std::string textToUse);

    int getXPos();
    int getYPos();
    std::string getText();
    void setText(std::string textToUse);

private:
    int xPos, yPos;

    std::string text;
};
