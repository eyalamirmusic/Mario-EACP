#pragma once

#include <string>

class LevelText
{
public:
    LevelText(int iXPosToUse, int iYPosToUse, std::string sTextToUse);
    ~LevelText();

    int getXPos();
    int getYPos();
    std::string getText();
    void setText(std::string sTextToUse);

private:
    int iXPos, iYPos;

    std::string sText;
};
