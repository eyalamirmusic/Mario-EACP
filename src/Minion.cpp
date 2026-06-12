#include "Minion.h"
#include "Core.h"
#include "JumpPhysics.h"

void Minion::update() {}
void Minion::draw(Renderer&, CIMG*) {}

int Minion::screenX() const
{
    return (int) xPos + (int) CCore::getMap().getXPos();
}

void Minion::drawAliveOrDead(
    Renderer& renderer, CIMG* img, int xOffset, int yOffset, bool flip)
{
    if (minionState != -2)
    {
        img->draw(renderer, screenX() + xOffset, (int) yPos + yOffset, flip);
    }
    else
    {
        img->drawVert(renderer, screenX() + xOffset, (int) yPos + yOffset);
    }
}

bool Minion::updateMinion()
{
    if (!minionSpawned)
    {
        spawn();
    }
    else
    {
        minionPhysics();
    }

    return minionSpawned;
}

void Minion::minionPhysics()
{
    if (jumpState == 1)
    {
        physicsState1();
    }
    else
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) xPos, (int) yPos + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            physicsState2();
        }
        else
        {
            jumpState = 0;
            onAnotherMinion = false;
            landed();
        }
    }
}

void Minion::landed() {}

void Minion::physicsState1()
{
    updateYPos(
        -JumpPhysics::riseStep(currentJumpSpeed, currentJumpDistance, jumpDistance));

    if (jumpDistance <= currentJumpDistance)
    {
        jumpState = 2;
    }
}

void Minion::physicsState2()
{
    updateYPos(
        (int) JumpPhysics::fallStep(currentFallingSpeed, startJumpSpeed, 1.06f));

    jumpState = 2;

    if (yPos >= Game::getGameState().gameHeight)
    {
        minionState = -1;
    }
}

void Minion::updateXPos()
{
    // ----- moveDirection: true = LEFT, false = RIGHT
    int dir = moveDirection ? -1 : 1;

    bool blocked =
        moveDirection
            ? CCore::getMap().checkCollisionLeftWall(
                  (int) xPos - moveSpeed, (int) yPos, hitBoxY, true)
            : CCore::getMap().checkCollisionRightWall(
                  (int) xPos + moveSpeed, (int) yPos, hitBoxX, hitBoxY, true);

    if (blocked)
    {
        hitWall();
    }
    else
    {
        xPos += dir * (jumpState == 0 ? moveSpeed : moveSpeed / 2.0f);
    }

    if (xPos < -hitBoxX)
    {
        minionState = -1;
    }
}

void Minion::hitWall()
{
    auto& music = Game::getMusic();
    moveDirection = !moveDirection;
    if (killOtherUnits && xPos > -CCore::getMap().getXPos() - 64
        && xPos < -CCore::getMap().getXPos() + Game::getGameState().gameWidth + 64
                      + hitBoxX)
        music.playChunk(music.cBLOCKHIT);
}

void Minion::updateYPos(int n)
{
    if (n > 0)
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) xPos, (int) yPos + n, hitBoxX, hitBoxY, true))
        {
            yPos += n;
        }
        else
        {
            if (jumpState == 1)
            {
                jumpState = 2;
            }
            updateYPos(n - 1);
        }
    }
    else if (n < 0)
    {
        if (!CCore::getMap().checkCollisionTop(
                (int) xPos, (int) yPos + n, hitBoxX, true))
        {
            yPos += n;
        }
        else
        {
            if (jumpState == 1)
            {
                jumpState = 2;
            }
            updateYPos(n + 1);
        }
    }

    if ((int) yPos % 2 == 1)
    {
        yPos += 1;
    }
}

void Minion::collisionEffect()
{
    if (minionSpawned)
        moveDirection = !moveDirection;
}

void Minion::collisionWithPlayer(bool) {}

void Minion::standardPlayerCollision(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        setMinionState(-2);
    }
    else if (TOP)
    {
        stomped();
    }
    else
    {
        sideHit();
    }
}

void Minion::stomped() {}

void Minion::sideHit()
{
    CCore::getMap().playerDeath(true, false);
}

void Minion::rewardStomp(int stompPoints, bool liftPlayer)
{
    auto& music = Game::getMusic();
    Player& player = CCore::getMap().getPlayer();

    player.resetJump();
    player.startJump(1);

    if (liftPlayer)
    {
        player.setYPos((float) player.getYPos() - 4);
    }

    points(stompPoints);
    music.playChunk(music.cSTOMP);
}

void Minion::stompShell()
{
    if (moveSpeed > 0)
    {
        moveSpeed = 0;
    }
    else
    {
        moveDirection =
            (xPos + hitBoxX) / 2
            < (CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
               + CCore::getMap().getPlayer().getHitBoxX())
                  / 2;
        moveSpeed = 6;
    }

    rewardStomp(100, true);
}

void Minion::sideHitShell()
{
    auto& music = Game::getMusic();
    if (moveSpeed == 0)
    {
        moveDirection = (xPos + hitBoxX / 2 < CCore::getMap().getPlayerCenterX());
        if (moveDirection)
            xPos -= CCore::getMap().getPlayer().getMoveSpeed() + 1;
        else
            xPos += CCore::getMap().getPlayer().getMoveSpeed() + 1;
        moveSpeed = 6;
        music.playChunk(music.cSTOMP);
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}

void Minion::collisionWithAnotherUnit() {};

void Minion::lockMinion() {}

void Minion::spawn()
{
    auto& state = Game::getGameState();
    if ((xPos >= -CCore::getMap().getXPos()
         && xPos <= -CCore::getMap().getXPos() + state.gameWidth)
        || (xPos + hitBoxX >= -CCore::getMap().getXPos()
            && xPos + hitBoxX <= -CCore::getMap().getXPos() + state.gameWidth))
    {
        minionSpawned = true;
    }
}

void Minion::startJump(int h)
{
    jumpState = 1;
    currentJumpSpeed = startJumpSpeed;
    jumpDistance = 32 * h + 16.0f;
    currentJumpDistance = 0;
}

void Minion::resetJump()
{
    jumpState = 0;
    currentFallingSpeed = 2.7f;
}

void Minion::points(int points)
{
    CCore::getMap().addPoints(
        (int) xPos + 7,
        (int) yPos,
        std::to_string(points * CCore::getMap().getPlayer().getComboPoints()),
        8,
        16);
    CCore::getMap().getPlayer().setScore(
        CCore::getMap().getPlayer().getScore()
        + points * CCore::getMap().getPlayer().getComboPoints());
    CCore::getMap().getPlayer().addComboPoints();
}

void Minion::minionDeathAnimation()
{
    xPos += (moveDirection ? -1.5f : 1.5f);
    yPos += 2 * (deadTime > 8 ? -1 : deadTime > 2 ? 1 : 4.25f);

    if (deadTime > 0)
    {
        --deadTime;
    }

    if (yPos > Game::getGameState().gameHeight)
    {
        minionState = -1;
    }
}

int Minion::getBloockID()
{
    return blockID;
}

void Minion::setBlockID(int blockIDToUse)
{
    blockID = blockIDToUse;
}

int Minion::getXPos()
{
    return (int) xPos;
}

int Minion::getYPos()
{
    return (int) yPos;
}

void Minion::setYPos(int yPosToUse)
{
    yPos = (float) yPosToUse;
}

Rect Minion::getHitBox()
{
    return {getXPos(), getYPos(), hitBoxX, hitBoxY};
}

int Minion::getMinionState()
{
    return minionState;
}

void Minion::setMinionState(int minionStateToUse)
{
    auto& music = Game::getMusic();
    minionState = minionStateToUse;
    if (minionStateToUse == -2)
    {
        deadTime = 16;
        yPos -= hitBoxY / 4;
        points(200);
        collisionOnlyWithPlayer = true;
        music.playChunk(music.cSHOT);
    }
}

bool Minion::getPowerUP()
{
    return true;
}