#pragma once

#include <string>

class MenuOption
{
public:
    MenuOption(std::string sTextToUse, int iXPosToUse, int iYPosToUse);
    ~MenuOption();

    std::string getText();
    void setText(std::string sTextToUse);

    int getXPos();
    int getYPos();

private:
    std::string sText;
    int iXPos, iYPos;
};
