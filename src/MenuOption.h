#pragma once

#include <string>

class MenuOption
{
public:
    MenuOption(std::string textToUse, int xPosToUse, int yPosToUse);

    std::string getText();
    void setText(std::string textToUse);

    int getXPos();
    int getYPos();

private:
    std::string text;
    int xPos, yPos;
};
