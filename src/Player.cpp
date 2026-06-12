#include "Player.h"
#include "GameTime.h"
#include "Core.h"
#include "JumpPhysics.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

Player::Player(Renderer& renderer, float xPosToUse, float yPosToUse)
{
    pos = {xPosToUse, yPosToUse};

    timePassed = GameTime::ticks();

    // ----- LOAD SPRITE
    EA::Vector<std::string> tempS;
    EA::Vector<unsigned int> tempI;

    srand((unsigned) time(NULL));

    // ----- 0
    tempS.add("mario/mario_death");
    tempI.add(0);
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 1
    tempS.add("mario/mario");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 2
    tempS.add("mario/mario_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 3
    tempS.add("mario/mario_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 4
    tempS.add("mario/mario_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 5
    tempS.add("mario/mario_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 6
    tempS.add("mario/mario_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 7
    tempS.add("mario/mario"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 8
    tempS.add("mario/mario_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 9
    tempS.add("mario/mario_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 10
    tempS.add("mario/mario_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 11
    tempS.add("mario/mario_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ---------- BIG
    // ----- 12
    tempS.add("mario/mario1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 13
    tempS.add("mario/mario1_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 14
    tempS.add("mario/mario1_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 15
    tempS.add("mario/mario1_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 16
    tempS.add("mario/mario1_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 17
    tempS.add("mario/mario1_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 18
    tempS.add("mario/mario1_squat"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 19
    tempS.add("mario/mario1_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 20
    tempS.add("mario/mario1_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 21
    tempS.add("mario/mario1_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 22
    tempS.add("mario/mario1_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 23
    tempS.add("mario/mario2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 24
    tempS.add("mario/mario2_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 25
    tempS.add("mario/mario2_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 26
    tempS.add("mario/mario2_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 27
    tempS.add("mario/mario2_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 28
    tempS.add("mario/mario2_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 29
    tempS.add("mario/mario2_squat"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 30
    tempS.add("mario/mario2_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 31
    tempS.add("mario/mario2_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 32
    tempS.add("mario/mario2_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 33
    tempS.add("mario/mario2_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 34
    tempS.add("mario/mario2s");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 35
    tempS.add("mario/mario2s_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 36
    tempS.add("mario/mario2s_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 37
    tempS.add("mario/mario2s_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 38
    tempS.add("mario/mario2s_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 39
    tempS.add("mario/mario2s_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 40
    tempS.add("mario/mario2s_squat"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 41
    tempS.add("mario/mario2s_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 42
    tempS.add("mario/mario2s_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 43
    tempS.add("mario/mario2s_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 44
    tempS.add("mario/mario2s_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 45
    tempS.add("mario/mario_s0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 46
    tempS.add("mario/mario_s0_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 47
    tempS.add("mario/mario_s0_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 48
    tempS.add("mario/mario_s0_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 49
    tempS.add("mario/mario_s0_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 50
    tempS.add("mario/mario_s0_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 51
    tempS.add("mario/mario_s0"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 52
    tempS.add("mario/mario_s0_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 53
    tempS.add("mario/mario_s0_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 54
    tempS.add("mario/mario_s0_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 55
    tempS.add("mario/mario_s0_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 56
    tempS.add("mario/mario_s1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 57
    tempS.add("mario/mario_s1_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 58
    tempS.add("mario/mario_s1_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 59
    tempS.add("mario/mario_s1_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 60
    tempS.add("mario/mario_s1_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 61
    tempS.add("mario/mario_s1_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 62
    tempS.add("mario/mario_s1"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 63
    tempS.add("mario/mario_s1_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 64
    tempS.add("mario/mario_s1_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 65
    tempS.add("mario/mario_s1_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 66
    tempS.add("mario/mario_s1_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- LOAD SPRITE

    // ----- 67
    tempS.add("mario/mario_lvlup");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
}

void Player::update()
{
    playerPhysics();
    movePlayer();

    if (frameID > 0)
    {
        --frameID;
    }
    else if (comboPoints > 1)
    {
        --comboPoints;
    }

    if (powerLVL == PowerLevel::Fire)
    {
        if (nextFireBallFrameID > 0)
        {
            --nextFireBallFrameID;
        }
    }

    if (inLevelDownAnimation)
    {
        if (inLevelDownAnimationFrameID > 0)
        {
            --inLevelDownAnimationFrameID;
        }
        else
        {
            unKillAble = false;
        }
    }
}

void Player::playerPhysics()
{
    auto& state = Game::getGameState();
    if (!CCore::getMap().getUnderWater())
    {
        if (jumpState == JumpState::Rising)
        {
            updateYPos(-JumpPhysics::riseStep(
                currentJumpSpeed, currentJumpDistance, jumpDistance));

            if (!state.keySpace && currentJumpDistance > 2 * Grid::TileSize
                && !springJump)
            {
                jumpDistance = Grid::HalfTile;
                currentJumpDistance = 0;
                currentJumpSpeed = JumpPhysics::MinRiseSpeed;
            }

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = JumpState::Falling;
            }
        }
        else
        {
            if (onPlatformID == -1)
            {
                onPlatformID = CCore::getMap().checkCollisionWithPlatform(
                    (int) pos.x, (int) pos.y, getHitBoxX(), getHitBoxY());
                if (onPlatformID >= 0)
                {
                    if (standingOnBlock())
                    {
                        onPlatformID = -1;
                        resetJump();
                    }
                    else
                    {
                        pos.y = (float) CCore::getMap()
                                    .getPlatform(onPlatformID)
                                    ->getPos()
                                    .y
                                - (float)getHitBoxY();
                        resetJump();
                        CCore::getMap().getPlatform(onPlatformID)->turnON();
                    }
                }
            }
            else
            {
                onPlatformID = CCore::getMap().checkCollisionWithPlatform(
                    (int) pos.x, (int) pos.y, getHitBoxX(), getHitBoxY());
            }

            if (onPlatformID >= 0)
            {
                if (standingOnBlock())
                {
                    onPlatformID = -1;
                    resetJump();
                }
                else
                {
                    pos.y += (float)CCore::getMap().getPlatform(onPlatformID)->getMoveY();
                    CCore::getMap().getPlatform(onPlatformID)->moveY();
                    CCore::getMap().setPos(
                        {CCore::getMap().getPos().x
                             - CCore::getMap().getPlatform(onPlatformID)->getMoveX(),
                         CCore::getMap().getPos().y});

                    jumpState = JumpState::Grounded;
                }
            }
            else if (!standingOnBlock())
            {
                if (nextFallFrameID > 0)
                {
                    --nextFallFrameID;
                }
                else
                {
                    updateYPos((int) JumpPhysics::fallStep(
                        currentFallingSpeed, startJumpSpeed, fallAcceleration));
                }

                jumpState = JumpState::Falling;

                setMarioSpriteID(5);
            }
            else if (jumpState == JumpState::Falling)
            {
                resetJump();
            }
            else
            {
                checkCollisionBot(0, 0);
            }
        }
    }
    else
    {
        if (nextBubbleTime + 685 < GameTime::ticks())
        {
            CCore::getMap().addBubble(
                {(int) (pos.x - CCore::getMap().getPos().x
                        + (float)(moveDirection ? getHitBoxX() - rand() % 8 : rand() % 8)),
                 (int) pos.y + 4});
            nextBubbleTime = GameTime::ticks() + rand() % 715;
        }

        if (jumpState == JumpState::Rising)
        {
            if (pos.y > (float)state.gameHeight - 12 * Grid::TileSize - Grid::HalfTile)
            {
                updateYPos(-2);
                currentJumpDistance += 2;

                swimingAnimation();

                if (jumpDistance <= currentJumpDistance)
                {
                    jumpState = JumpState::Falling;
                    currentJumpDistance = 0;
                    nextFallFrameID = 4;
                }
            }
            else
            {
                jumpState = JumpState::Falling;
                nextFallFrameID = 14;
                currentJumpDistance = 0;
            }
        }
        else
        {
            if (!standingOnBlock())
            {
                if (nextFallFrameID > 0)
                {
                    --nextFallFrameID;
                }
                else
                {
                    if (currentJumpDistance < Grid::TileSize)
                    {
                        updateYPos(1);
                        ++currentJumpDistance;
                    }
                    else
                    {
                        updateYPos(2);
                    }
                }

                jumpState = JumpState::Falling;

                swimingAnimation();
            }
            else if (jumpState == JumpState::Falling)
            {
                resetJump();
            }
        }
    }
}

void Player::movePlayer()
{
    if (move && !changeMoveDirection && (!squat || powerLVL == PowerLevel::Small))
    {
        if (moveSpeed > currentMaxMove)
        {
            --moveSpeed;
        }
        else if (GameTime::ticks() - (100 + 35 * moveSpeed) >= timePassed
                 && moveSpeed < currentMaxMove)
        {
            ++moveSpeed;
            timePassed = GameTime::ticks();
        }
        else if (moveSpeed == 0)
        {
            moveSpeed = 1;
        }
    }
    else
    {
        if (GameTime::ticks()
                    - (50
                       + 15 * (currentMaxMove - moveSpeed)
                             * (squat && powerLVL > PowerLevel::Small ? 6 : 1))
                > timePassed
            && moveSpeed != 0)
        {
            --moveSpeed;
            timePassed = GameTime::ticks();
            if (jumpState == JumpState::Grounded && !CCore::getMap().getUnderWater())
                setMarioSpriteID(6);
        }

        if (changeMoveDirection && moveSpeed <= 1)
        {
            moveDirection = newMoveDirection;
            changeMoveDirection = false;
            move = true;
        }
    }

    if (moveSpeed > 0)
    {
        if (moveDirection)
        {
            updateXPos(moveSpeed);
        }
        else
        {
            updateXPos(-moveSpeed);
        }

        // ----- SPRITE ANIMATION
        if (CCore::getMap().getUnderWater())
        {
            swimingAnimation();
        }
        else if (!changeMoveDirection && jumpState == JumpState::Grounded && move)
        {
            moveAnimation();
        }
        // ----- SPRITE ANIMATION
    }
    else if (jumpState == JumpState::Grounded)
    {
        setMarioSpriteID(1);
        updateXPos(0);
    }
    else
    {
        updateXPos(0);
    }

    if (squat && !CCore::getMap().getUnderWater() && powerLVL > PowerLevel::Small)
    {
        setMarioSpriteID(7);
    }
}

void Player::powerUPAnimation()
{
    if (inLevelDownAnimation)
    {
        if (inLevelAnimationFrameID % 15 < 5)
        {
            spriteID = 12;
            if (inLevelAnimationFrameID != 0 && inLevelAnimationFrameID % 15 == 0)
            {
                pos.y += 16;
                pos.x -= 4;
            }
        }
        else if (inLevelAnimationFrameID % 15 < 10)
        {
            spriteID = 67;
            if (inLevelAnimationFrameID % 15 == 5)
            {
                pos.y += 16;
                pos.x += 1;
            }
        }
        else
        {
            spriteID = 1;
            if (inLevelAnimationFrameID % 15 == 10)
            {
                pos.y -= Grid::TileSize;
                pos.x += 3;
            }
        }

        ++inLevelAnimationFrameID;
        if (inLevelAnimationFrameID > 59)
        {
            inLevelAnimation = false;
            pos.y += Grid::TileSize;
            if (jumpState != JumpState::Grounded)
            {
                setMarioSpriteID(5);
            }
        }
    }
    else if (powerLVL == PowerLevel::Super)
    {
        if (inLevelAnimationFrameID % 15 < 5)
        {
            spriteID = 1;
            if (inLevelAnimationFrameID != 0 && inLevelAnimationFrameID % 15 == 0)
            {
                pos.y += Grid::TileSize;
                pos.x += 4;
            }
        }
        else if (inLevelAnimationFrameID % 15 < 10)
        {
            spriteID = 67;
            if (inLevelAnimationFrameID % 15 == 5)
            {
                pos.y -= 16;
                pos.x -= 3;
            }
        }
        else
        {
            spriteID = 12;
            if (inLevelAnimationFrameID % 15 == 10)
            {
                pos.y -= 16;
                pos.x -= 1;
            }
        }

        ++inLevelAnimationFrameID;
        if (inLevelAnimationFrameID > 59)
        {
            inLevelAnimation = false;
            if (jumpState != JumpState::Grounded)
            {
                setMarioSpriteID(5);
            }
        }
    }
    else if (powerLVL == PowerLevel::Fire)
    {
        if (inLevelAnimationFrameID % 10 < 5)
        {
            spriteID = spriteID % 11 + 22;
        }
        else
        {
            spriteID = spriteID % 11 + 33;
        }

        ++inLevelAnimationFrameID;
        if (inLevelAnimationFrameID > 59)
        {
            inLevelAnimation = false;
            if (jumpState != JumpState::Grounded)
            {
                setMarioSpriteID(5);
            }
            spriteID = spriteID % 11 + 22;
        }
    }
    else
    {
        inLevelAnimation = false;
    }
}

void Player::moveAnimation()
{
    if (GameTime::ticks() - 65 + moveSpeed * 4 > moveAnimationTime)
    {
        moveAnimationTime = GameTime::ticks();
        if (spriteID >= 4 + 11 * static_cast<int>(powerLVL))
        {
            setMarioSpriteID(2);
        }
        else
        {
            ++spriteID;
        }
    }
}

void Player::swimingAnimation()
{
    if (GameTime::ticks() - 105 > moveAnimationTime)
    {
        moveAnimationTime = GameTime::ticks();
        if (spriteID % 11 == 8)
        {
            setMarioSpriteID(9);
        }
        else
        {
            setMarioSpriteID(8);
        }
    }
}

void Player::startMove()
{
    moveAnimationTime = GameTime::ticks();
    timePassed = GameTime::ticks();
    moveSpeed = 1;
    move = true;
    if (CCore::getMap().getUnderWater())
    {
        setMarioSpriteID(8);
    }
}

void Player::resetMove()
{
    --moveSpeed;
    move = false;
}

void Player::stopMove()
{
    moveSpeed = 0;
    move = false;
    changeMoveDirection = false;
    squat = false;
    setMarioSpriteID(1);
}

void Player::startRun()
{
    currentMaxMove = maxMove + (CCore::getMap().getUnderWater() ? 0 : 2);

    createFireBall();
}

void Player::resetRun()
{
    currentMaxMove = maxMove;
}

void Player::createFireBall()
{
    auto& music = Game::getMusic();
    if (powerLVL == PowerLevel::Fire)
    {
        if (nextFireBallFrameID <= 0)
        {
            CCore::getMap().addPlayerFireBall(
                {(int) (pos.x - CCore::getMap().getPos().x
                        + (float)(moveDirection ? getHitBoxX() : -Grid::TileSize)),
                 (int) (pos.y + (float)(getHitBoxY() / 2))},
                !moveDirection);
            nextFireBallFrameID = 16;
            music.playChunk(Music::eChunk::cFIREBALL);
        }
    }
}

void Player::jump()
{
    if (CCore::getMap().getUnderWater())
    {
        startJump(1);
        nextBubbleTime -= 65;
    }
    else if (jumpState == JumpState::Grounded)
    {
        startJump(4);
    }
}

void Player::startJump(int h)
{
    auto& music = Game::getMusic();
    currentJumpSpeed = startJumpSpeed;
    jumpDistance = (float) (Grid::TileSize * h) + jumpDistanceBonus;
    currentJumpDistance = 0;

    if (!CCore::getMap().getUnderWater())
    {
        setMarioSpriteID(5);
    }
    else
    {
        if (jumpState == JumpState::Grounded)
        {
            moveAnimationTime = GameTime::ticks();
            setMarioSpriteID(8);
            swimingAnimation();
        }
        music.playChunk(Music::eChunk::cSWIM);
    }

    if (h > 1)
    {
        if (powerLVL == PowerLevel::Small)
        {
            music.playChunk(Music::eChunk::cJUMP);
        }
        else
        {
            music.playChunk(Music::eChunk::cJUMPBIG);
        }
    }

    jumpState = JumpState::Rising;
}

void Player::resetJump()
{
    jumpState = JumpState::Grounded;
    jumpDistance = 0;
    currentJumpDistance = 0;
    currentFallingSpeed = 2.7f;
    nextFallFrameID = 0;
    springJump = false;
}

void Player::updateXPos(int n)
{
    checkCollisionBot(n, 0);
    checkCollisionCenter(n, 0);
    if (n > 0)
    {
        if (!CCore::getMap().checkCollisionRightWall(
                (int) (pos.x - CCore::getMap().getPos().x + (float)n),
                (int) pos.y,
                getHitBoxX(),
                getHitBoxY(),
                true)
            && (powerLVL == PowerLevel::Small ? true
                              : (!CCore::getMap().checkCollisionRB(
                                    (int) (pos.x - CCore::getMap().getPos().x + (float)n),
                                    (int) pos.y,
                                    getHitBoxX(),
                                    getHitBoxY() / 2,
                                    true))))
        {
            if (pos.x >= 416 && CCore::getMap().getMoveMap())
            {
                CCore::getMap().moveMap(-n, 0);
            }
            else
            {
                pos.x += (float)n;
            }
        }
        else
        {
            updateXPos(n - 1);
            if (moveSpeed > 1 && jumpState == JumpState::Grounded)
                --moveSpeed;
        }
    }
    else if (n < 0)
    {
        if (!CCore::getMap().checkCollisionLeftWall(
                (int) (pos.x - CCore::getMap().getPos().x + (float)n),
                (int) pos.y,
                getHitBoxY(),
                true)
            && (powerLVL == PowerLevel::Small ? true
                              : (!CCore::getMap().checkCollisionLB(
                                    (int) (pos.x - CCore::getMap().getPos().x + (float)n),
                                    (int) pos.y,
                                    getHitBoxY() / 2,
                                    true))))
        {
            if (pos.x <= 192 && CCore::getMap().getPos().x != 0
                && CCore::getMap().getMoveMap()
                && Game::getGameState().canMoveBackward)
            {
                CCore::getMap().moveMap(-n, 0);
            }
            else if (pos.x - CCore::getMap().getPos().x + (float)n >= 0 && pos.x >= 0)
            {
                pos.x += (float)n;
            }
            else if (Game::getGameState().canMoveBackward && pos.x >= 0)
            {
                updateXPos(n + 1);
            }
        }
        else
        {
            updateXPos(n + 1);
            if (moveSpeed > 1 && jumpState == JumpState::Grounded)
                --moveSpeed;
        }
    }
}

void Player::updateYPos(int n)
{
    if (n > 0)
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) (pos.x - CCore::getMap().getPos().x),
                (int) pos.y + n,
                getHitBoxX(),
                getHitBoxY(),
                true))
        {
            pos.y += (float)n;
        }
        else
        {
            if (jumpState == JumpState::Falling)
            {
                jumpState = JumpState::Grounded;
            }
            updateYPos(n - 1);
        }
    }
    else if (n < 0)
    {
        bool left = CCore::getMap().checkCollisionLT(
            (int) (pos.x - CCore::getMap().getPos().x + 2), (int) pos.y + n, false);
        bool right = CCore::getMap().checkCollisionRT(
            (int) (pos.x - CCore::getMap().getPos().x - 2),
            (int) pos.y + n,
            getHitBoxX(),
            false);

        if (CCore::getMap().checkCollisionWithPlatform(
                (int) pos.x, (int) pos.y, 0, 0)
                >= 0
            || CCore::getMap().checkCollisionWithPlatform(
                   (int) pos.x, (int) pos.y, getHitBoxX(), 0)
                   >= 0)
        {
            jumpState = JumpState::Falling;
        }
        else if (!left && !right)
        {
            pos.y += (float)n;
        }
        else
        {
            if (jumpState == JumpState::Rising)
            {
                int leftInset = (int) (pos.x - CCore::getMap().getPos().x) % Grid::TileSize;
                int rightInset =
                    (int) (pos.x + (float)getHitBoxX() - CCore::getMap().getPos().x) % Grid::TileSize;

                if (left != right)
                {
                    // ----- One corner hit: use that block, unless barely
                    //       overlapping - then slide off its edge instead
                    bool hitRight = right;
                    Vector2 t = hitRight
                                    ? getBlockRT(pos.x - CCore::getMap().getPos().x,
                                                 pos.y + (float)n)
                                    : getBlockLT(pos.x - CCore::getMap().getPos().x,
                                                 pos.y + (float)n);

                    if (!CCore::getMap().getBlockAt(t.x, t.y)->getVisible())
                    {
                        bumpBlock(t, n);
                    }
                    else if (hitRight ? rightInset <= 8 : leftInset >= 24)
                    {
                        updateXPos(hitRight ? -rightInset : Grid::TileSize - leftInset);
                    }
                    else if (CCore::getMap().getBlockAt(t.x, t.y)->getUse())
                    {
                        bumpBlock(t, n);
                    }
                    else
                    {
                        jumpState = JumpState::Falling;
                    }
                }
                else
                {
                    // ----- Both corners hit: use the block with more overlap
                    Vector2 t = rightInset > Grid::TileSize - leftInset
                                    ? getBlockRT(pos.x - CCore::getMap().getPos().x,
                                                 pos.y + (float)n)
                                    : getBlockLT(pos.x - CCore::getMap().getPos().x,
                                                 pos.y + (float)n);

                    if (CCore::getMap().getBlockAt(t.x, t.y)->getUse())
                    {
                        if (CCore::getMap().blockUse(t, Map::BlockHitSide::Top))
                        {
                            jumpState = JumpState::Falling;
                        }
                    }
                    else
                    {
                        jumpState = JumpState::Falling;
                    }
                }
            }

            updateYPos(n + 1);
        }
    }

    if ((int) pos.y % 2 == 1)
    {
        pos.y += 1;
    }

    if (!CCore::getMap().getInEvent()
        && pos.y - (float)getHitBoxY() > (float)Game::getGameState().gameHeight)
    {
        CCore::getMap().playerDeath(false, true);
        pos.y = -80;
    }
}

void Player::bumpBlock(Vector2 t, int n)
{
    if (CCore::getMap().blockUse(t, Map::BlockHitSide::Top))
    {
        jumpState = JumpState::Falling;
    }
    else
    {
        pos.y += (float)n;
    }
}

bool Player::standingOnBlock()
{
    return CCore::getMap().checkCollisionBottom(
        (int) (pos.x - CCore::getMap().getPos().x),
        (int) pos.y + 2,
        getHitBoxX(),
        getHitBoxY(),
        true);
}

bool Player::checkCollisionBot(int nX, int nY)
{
    float baseX = pos.x - CCore::getMap().getPos().x + (float)nX;

    for (Vector2 t: {getBlockLB(baseX, pos.y + (float)nY), getBlockRB(baseX, pos.y + (float)nY)})
    {
        if (CCore::getMap().getBlockAt(t.x, t.y)->getUse())
        {
            CCore::getMap().blockUse(t, Map::BlockHitSide::Bottom);
        }
    }

    return true;
}

bool Player::checkCollisionCenter(int nX, int nY)
{
    float baseX = pos.x - CCore::getMap().getPos().x + (float)nX;

    auto probe = [&](float nYPos)
    {
        for (Vector2 t: {getBlockLC(baseX, nYPos), getBlockRC(baseX, nYPos)})
        {
            if (CCore::getMap().getBlockAt(t.x, t.y)->getUse())
            {
                CCore::getMap().blockUse(t, Map::BlockHitSide::Center);
            }
        }
    };

    if (powerLVL == PowerLevel::Small)
    {
        probe(pos.y + (float)nY);
    }
    else
    {
        probe(pos.y + (float)nY + Grid::HalfTile);
        probe(pos.y + (float)nY - Grid::HalfTile);
    }

    return true;
}

Vector2 Player::getBlockLB(float nX, float nY)
{
    return CCore::getMap().getBlockID((int) nX + 1, (int) nY + getHitBoxY() + 2);
}

Vector2 Player::getBlockRB(float nX, float nY)
{
    return CCore::getMap().getBlockID((int) nX + getHitBoxX() - 1,
                                      (int) nY + getHitBoxY() + 2);
}

Vector2 Player::getBlockLC(float nX, float nY)
{
    return CCore::getMap().getBlockID((int) nX - 1, (int) nY + getHitBoxY() / 2);
}

Vector2 Player::getBlockRC(float nX, float nY)
{
    return CCore::getMap().getBlockID((int) nX + getHitBoxX() + 1,
                                      (int) nY + getHitBoxY() / 2);
}

Vector2 Player::getBlockLT(float nX, float nY)
{
    return CCore::getMap().getBlockID((int) nX + 1, (int) nY);
}

Vector2 Player::getBlockRT(float nX, float nY)
{
    return CCore::getMap().getBlockID((int) nX + getHitBoxX() - 1, (int) nY);
}

void Player::draw(Renderer& renderer)
{
    if (!inLevelDownAnimation || CCore::getMap().getInEvent())
    {
        mario[getMarioSpriteID()]->getTexture()->draw(
            renderer,
            (int) pos.x,
            (int) pos.y + (CCore::getMap().getInEvent() ? 0 : 2),
            !moveDirection);
    }
    else
    {
        if (inLevelDownAnimationFrameID % 15
            < (inLevelDownAnimationFrameID > 120  ? 7
               : inLevelDownAnimationFrameID > 90 ? 9
               : inLevelDownAnimationFrameID > 60 ? 11
               : inLevelDownAnimationFrameID > 30 ? 13
                                                  : 14))
        {
            mario[getMarioSpriteID()]->getTexture()->draw(
                renderer,
                (int) pos.x,
                (int) pos.y + (CCore::getMap().getInEvent() ? 0 : 2),
                !moveDirection);
        }
    }
}

int Player::getMarioSpriteID()
{
    auto& menu = Game::getMM();
    if (starEffect && !inLevelAnimation && menu.getViewID() == MenuManager::gameState::eGame)
    {
        if (unKillAbleTimeFrameID <= 0)
        {
            starEffect = unKillAble = false;
        }

        if (unKillAbleTimeFrameID == 35)
        {
            Game::getMusic().changeMusic(true, true);
        }

        ++unKillAbleFrameID;

        --unKillAbleTimeFrameID;

        if (unKillAbleTimeFrameID < 90)
        {
            if (unKillAbleFrameID < 5)
            {
                return powerLVL < PowerLevel::Super    ? spriteID + 44
                       : powerLVL == PowerLevel::Fire ? spriteID
                                       : spriteID + 11;
            }
            else if (unKillAbleFrameID < 10)
            {
                return powerLVL < PowerLevel::Super    ? spriteID + 55
                       : powerLVL == PowerLevel::Fire ? spriteID + 11
                                       : spriteID + 22;
            }
            else
            {
                unKillAbleFrameID = 0;
            }
        }
        else
        {
            if (unKillAbleFrameID < 20)
            {
                return powerLVL < PowerLevel::Super    ? spriteID + 44
                       : powerLVL == PowerLevel::Fire ? spriteID
                                       : spriteID + 11;
            }
            else if (unKillAbleFrameID < 40)
            {
                return powerLVL < PowerLevel::Super    ? spriteID + 55
                       : powerLVL == PowerLevel::Fire ? spriteID + 11
                                       : spriteID + 22;
            }
            else
            {
                unKillAbleFrameID = 0;
            }
        }
    }

    return spriteID;
}

void Player::setMarioSpriteID(int id)
{
    spriteID = id + 11 * static_cast<int>(powerLVL);
}

int Player::getHitBoxX()
{
    return powerLVL == PowerLevel::Small ? smallX : bigX;
}

int Player::getHitBoxY()
{
    return powerLVL == PowerLevel::Small ? smallY : squat ? 44 : bigY;
}

Rect Player::getHitBox()
{
    return {(int) pos.x, (int) pos.y, getHitBoxX(), getHitBoxY()};
}

void Player::addCoin()
{
    ++coins;
    score += 100;
}

void Player::setMoveDirection(bool moveDirectionToUse)
{
    moveDirection = moveDirectionToUse;
}

bool Player::getChangeMoveDirection()
{
    return changeMoveDirection;
}

void Player::setChangeMoveDirection()
{
    changeMoveDirection = true;
    newMoveDirection = !moveDirection;
}

bool Player::getInLevelAnimation()
{
    return inLevelAnimation;
}

void Player::setInLevelAnimation(bool inLevelAnimationToUse)
{
    inLevelAnimation = inLevelAnimationToUse;
}

int Player::getPowerLVL()
{
    return static_cast<int>(powerLVL);
}

void Player::setPowerLVL(int powerLVLToUse)
{
    auto& music = Game::getMusic();
    if (powerLVLToUse <= 2)
    {
        if (static_cast<int>(powerLVL) < powerLVLToUse)
        {
            music.playChunk(Music::eChunk::cMUSHROOMMEAT);
            setScore(getScore() + 1000);
            CCore::getMap().addPoints(
                {(int) CCore::getMap().getPlayerCenterX(), (int) pos.y + Grid::HalfTile},
                "1000",
                8,
                16);
            inLevelAnimation = true;
            inLevelAnimationFrameID = 0;
            inLevelDownAnimationFrameID = 0;
            inLevelDownAnimation = false;
            powerLVL = static_cast<PowerLevel>(powerLVLToUse);
        }
        else if (powerLVL > PowerLevel::Small)
        {
            music.playChunk(Music::eChunk::cSHRINK);
            inLevelDownAnimation = true;
            inLevelDownAnimationFrameID = 180;
            inLevelAnimation = true;
            inLevelAnimationFrameID = 0;
            powerLVL = PowerLevel::Small;
            unKillAble = true;
        }
    }
    else
    {
        ++numOfLives;
        CCore::getMap().addPoints(
            {(int) CCore::getMap().getPlayerCenterX(), (int) pos.y + Grid::HalfTile},
            "1UP",
            10,
            14);
        music.playChunk(Music::eChunk::cONEUP);
    }
}

void Player::resetPowerLVL()
{
    powerLVL = PowerLevel::Small;
    spriteID = 1;
}

int Player::getNumOfLives()
{
    return numOfLives;
}

bool Player::getStarEffect()
{
    return starEffect;
}

void Player::setStarEffect(bool starEffectToUse)
{
    auto& music = Game::getMusic();
    if (starEffectToUse && starEffect != starEffectToUse)
    {
        music.playMusic(Music::eMusic::mSTAR);
    }
    starEffect = starEffectToUse;
    unKillAble = starEffectToUse;

    unKillAbleFrameID = 0;

    unKillAbleTimeFrameID = 550;
}

bool Player::getUnkillAble()
{
    return unKillAble;
}

void Player::setNumOfLives(int numOfLivesToUse)
{
    numOfLives = numOfLivesToUse;
}

int Player::getMoveSpeed()
{
    return moveSpeed;
}

JumpState Player::getJumpState()
{
    return jumpState;
}

bool Player::getMove()
{
    return move;
}

bool Player::getMoveDirection()
{
    return moveDirection;
}

void Player::setNextFallFrameID(int nextFallFrameIDToUse)
{
    nextFallFrameID = nextFallFrameIDToUse;
}

void Player::setCurrentJumpSpeed(float currentJumpSpeedToUse)
{
    currentJumpSpeed = currentJumpSpeedToUse;
}

void Player::setMoveSpeed(int moveSpeedToUse)
{
    moveSpeed = moveSpeedToUse;
}

bool Player::getSquat()
{
    return squat;
}

void Player::setSquat(bool squatToUse)
{
    if (squatToUse && squat != squatToUse)
    {
        if (powerLVL > PowerLevel::Small)
        {
            pos.y += 20;
        }
        squat = squatToUse;
    }
    else if (squat != squatToUse && !CCore::getMap().getUnderWater())
    {
        if (powerLVL > PowerLevel::Small)
        {
            pos.y -= 20;
        }
        squat = squatToUse;
    }
}

void Player::setSpringJump(bool springJumpToUse)
{
    springJump = springJumpToUse;
}

unsigned int Player::getScore()
{
    return score;
}

void Player::setScore(unsigned int scoreToUse)
{
    score = scoreToUse;
}

void Player::addComboPoints()
{
    ++comboPoints;
    frameID = 40;
}

int Player::getComboPoints()
{
    return comboPoints;
}

unsigned int Player::getCoins()
{
    return coins;
}

void Player::setCoins(unsigned int coinsToUse)
{
    coins = coinsToUse;
}

Sprite* Player::getMarioSprite()
{
    return mario[1 + 11 * static_cast<int>(powerLVL)];
}

CIMG* Player::getMarioLVLUP()
{
    return marioLVLUP;
}