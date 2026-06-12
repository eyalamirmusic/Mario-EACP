#include "Spring.h"
#include "Core.h"
#include "Grid.h"

Spring::Spring(PointF posToUse)
{
    pos = posToUse.translated(0, 2);

    hitBoxX = Grid::TileSize;
    hitBoxY = 72;

    blockID = CCore::getMap().getThemedBlockID(37, 40);

    minionState = 0;
}

void Spring::update()
{
    if (inAnimation)
    {
        if (Game::getGameState().keySpace)
        {
            extraJump = true;
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().setNextFallFrameID(16);
        }
        else
        {
            CCore::getMap().getPlayer().stopMove();
        }

        CCore::getMap().getPlayer().setMarioSpriteID(5);
        if (nextFrameID <= 0)
        {
            switch (minionState)
            {
                case 0:
                    blockID = blockID == 37 ? 38 : 41;
                    minionState = 1;
                    CCore::getMap().getPlayer().setPos(
                        {CCore::getMap().getPlayer().getPos().x,
                         CCore::getMap().getPlayer().getPos().y + 16.0f});
                    break;
                case 1:
                    blockID = blockID == 38 ? 39 : 42;
                    minionState = 2;
                    CCore::getMap().getPlayer().setPos(
                        {CCore::getMap().getPlayer().getPos().x,
                         CCore::getMap().getPlayer().getPos().y + 16.0f});
                    break;
                case 2:
                    blockID = blockID == 39 ? 38 : 41;
                    minionState = 3;
                    CCore::getMap().getPlayer().setPos(
                        {CCore::getMap().getPlayer().getPos().x,
                         CCore::getMap().getPlayer().getPos().y - 16.0f});
                    break;
                case 3:
                    blockID = blockID == 38 ? 37 : 40;
                    minionState = 0;
                    CCore::getMap().getPlayer().setPos(
                        {CCore::getMap().getPlayer().getPos().x,
                         CCore::getMap().getPlayer().getPos().y - 16.0f});
                    CCore::getMap().getPlayer().resetJump();
                    CCore::getMap().getPlayer().startJump(4 + (extraJump ? 5 : 0));
                    CCore::getMap().getPlayer().setSpringJump(true);
                    CCore::getMap().getPlayer().startMove();
                    if (extraJump)
                        CCore::getMap().getPlayer().setCurrentJumpSpeed(10.5f);
                    inAnimation = false;
                    break;
            }
            nextFrameID = 4;
        }
        else
        {
            --nextFrameID;
        }
    }
}

void Spring::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, screenX(), (int) pos.y, false);
}

void Spring::minionPhysics() {}

void Spring::collisionWithPlayer(bool TOP)
{
    if (!inAnimation)
    {
        if (TOP && CCore::getMap().getPlayer().getJumpState() == JumpState::Falling)
        {
            CCore::getMap().getPlayer().stopMove();
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().setNextFallFrameID(16);
            inAnimation = true;
            extraJump = false;
            Game::getGameState().keySpace = false;
        }
        else
        {
            if (CCore::getMap().getPlayer().getMoveDirection())
            {
                CCore::getMap().getPlayer().setPos(
                    {(float) CCore::getMap().getPlayer().getPos().x
                         - (float) CCore::getMap().getPlayer().getMoveSpeed(),
                     CCore::getMap().getPlayer().getPos().y});
            }
            else
            {
                CCore::getMap().getPlayer().setPos(
                    {(float) CCore::getMap().getPlayer().getPos().x
                         + (float) CCore::getMap().getPlayer().getMoveSpeed(),
                     CCore::getMap().getPlayer().getPos().y});
            }
        }
    }
}

void Spring::setMinionState(int) {}