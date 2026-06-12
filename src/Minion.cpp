#include "Minion.h"
#include "Core.h"
#include "JumpPhysics.h"
#include "Grid.h"

void Minion::update() {}
void Minion::draw(Renderer&, CIMG*) {}

int Minion::screenX() const
{
    return (int) pos.x + (int) CCore::getMap().getPos().x;
}

void Minion::drawAliveOrDead(
    Renderer& renderer, CIMG* img, int xOffset, int yOffset, bool flip)
{
    if (minionState != -2)
    {
        img->draw(renderer, screenX() + xOffset, (int) pos.y + yOffset, flip);
    }
    else
    {
        img->drawVert(renderer, screenX() + xOffset, (int) pos.y + yOffset);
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
    if (jumpState == JumpState::Rising)
    {
        physicsState1();
    }
    else
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) pos.x, (int) pos.y + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            physicsState2();
        }
        else
        {
            jumpState = JumpState::Grounded;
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
        jumpState = JumpState::Falling;
    }
}

void Minion::physicsState2()
{
    updateYPos(
        (int) JumpPhysics::fallStep(currentFallingSpeed, startJumpSpeed, fallAcceleration));

    jumpState = JumpState::Falling;

    if (pos.y >= (float)Game::getGameState().gameHeight)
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
                  (int) pos.x - moveSpeed, (int) pos.y, hitBoxY, true)
            : CCore::getMap().checkCollisionRightWall(
                  (int) pos.x + moveSpeed, (int) pos.y, hitBoxX, hitBoxY, true);

    if (blocked)
    {
        hitWall();
    }
    else
    {
        pos.x += (float)dir * (jumpState == JumpState::Grounded ? (float)moveSpeed : (float)moveSpeed / 2.0f);
    }

    if (pos.x < (float)-hitBoxX)
    {
        minionState = -1;
    }
}

void Minion::hitWall()
{
    auto& music = Game::getMusic();
    moveDirection = !moveDirection;
    if (killOtherUnits && pos.x > -CCore::getMap().getPos().x - 2 * Grid::TileSize
        && pos.x < -CCore::getMap().getPos().x + (float)Game::getGameState().gameWidth
                       + 2 * Grid::TileSize
                       + (float)hitBoxX)
        music.playChunk(Music::eChunk::cBLOCKHIT);
}

void Minion::updateYPos(int n)
{
    if (n > 0)
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) pos.x, (int) pos.y + n, hitBoxX, hitBoxY, true))
        {
            pos.y += (float)n;
        }
        else
        {
            if (jumpState == JumpState::Rising)
            {
                jumpState = JumpState::Falling;
            }
            updateYPos(n - 1);
        }
    }
    else if (n < 0)
    {
        if (!CCore::getMap().checkCollisionTop(
                (int) pos.x, (int) pos.y + n, hitBoxX, true))
        {
            pos.y += (float)n;
        }
        else
        {
            if (jumpState == JumpState::Rising)
            {
                jumpState = JumpState::Falling;
            }
            updateYPos(n + 1);
        }
    }

    if ((int) pos.y % 2 == 1)
    {
        pos.y += 1;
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
        player.setPos({player.getPos().x, (float) player.getPos().y - 4});
    }

    points(stompPoints);
    music.playChunk(Music::eChunk::cSTOMP);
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
            (pos.x + (float)hitBoxX) / 2
            < (CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x
               + (float)CCore::getMap().getPlayer().getHitBoxX())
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
        moveDirection = (pos.x + (float)(hitBoxX / 2) < CCore::getMap().getPlayerCenterX());
        if (moveDirection)
            pos.x -= (float)CCore::getMap().getPlayer().getMoveSpeed() + 1;
        else
            pos.x += (float)CCore::getMap().getPlayer().getMoveSpeed() + 1;
        moveSpeed = 6;
        music.playChunk(Music::eChunk::cSTOMP);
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
    if ((pos.x >= -CCore::getMap().getPos().x
         && pos.x <= -CCore::getMap().getPos().x + (float)state.gameWidth)
        || (pos.x + (float)hitBoxX >= -CCore::getMap().getPos().x
            && pos.x + (float)hitBoxX <= -CCore::getMap().getPos().x + (float)state.gameWidth))
    {
        minionSpawned = true;
    }
}

void Minion::startJump(int h)
{
    jumpState = JumpState::Rising;
    currentJumpSpeed = startJumpSpeed;
    jumpDistance = (float) (Grid::TileSize * h) + jumpDistanceBonus;
    currentJumpDistance = 0;
}

void Minion::resetJump()
{
    jumpState = JumpState::Grounded;
    currentFallingSpeed = 2.7f;
}

void Minion::points(int points)
{
    CCore::getMap().addPoints(
        {(int) pos.x + 7, (int) pos.y},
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
    pos += {moveDirection ? -1.5f : 1.5f,
            2
                * (deadTime > 8   ? -1
                   : deadTime > 2 ? 1
                                  : 4.25f)};

    if (deadTime > 0)
    {
        --deadTime;
    }

    if (pos.y > (float)Game::getGameState().gameHeight)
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

Rect Minion::getHitBox()
{
    return {(int) pos.x, (int) pos.y, hitBoxX, hitBoxY};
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
        pos.y -= (float)(hitBoxY / 4);
        points(200);
        collisionOnlyWithPlayer = true;
        music.playChunk(Music::eChunk::cSHOT);
    }
}

bool Minion::getPowerUP()
{
    return true;
}