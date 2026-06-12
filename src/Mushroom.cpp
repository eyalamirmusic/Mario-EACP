#include "Mushroom.h"
#include "Core.h"

Mushroom::Mushroom(int nX, int yPosToUse, bool powerUPToUse, int xToUse, int yToUse)
{
    xPos = (float) nX;
    yPos = (float) yPosToUse - 2;

    blockID = powerUPToUse ? 2 : CCore::getMap().getLevelType() == 1 ? 25 : 3;
    moveSpeed = 2;
    minionSpawned = true;
    moveDirection = false;
    powerUP = powerUPToUse;
    collisionOnlyWithPlayer = true;

    minionState = 0;

    x = xToUse;
    y = yToUse;
}

void Mushroom::update()
{
    if (inSpawnState)
    {
        updateSpawnAnimation();
    }
    else
    {
        updateXPos();
    }
}

bool Mushroom::updateMinion()
{
    if (!inSpawnState)
    {
        minionPhysics();
    }

    return minionSpawned;
}

void Mushroom::draw(Renderer& renderer, CIMG* img)
{
    if (minionState >= 0)
    {
        img->draw(renderer, screenX(), (int) yPos + 2, false);
        if (inSpawnState)
        {
            drawSpawnBlock(renderer, 0, 2);
        }
    }
}

void Mushroom::collisionWithPlayer(bool)
{
    auto& music = Game::getMusic();
    if (!inSpawnState && minionState == 0)
    {
        if (powerUP)
        {
            CCore::getMap().getPlayer().setPowerLVL(
                CCore::getMap().getPlayer().getPowerLVL() + 1);
        }
        else
        {
            CCore::getMap().getPlayer().setNumOfLives(
                CCore::getMap().getPlayer().getNumOfLives() + 1);
            CCore::getMap().addPoints((int) xPos, (int) yPos, "1UP", 10, 14);
            music.playChunk(music.cONEUP);
        }
        minionState = -1;
    }
}

void Mushroom::setMinionState(int) {}