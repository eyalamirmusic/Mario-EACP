#include "Player.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

Player::Player(SDL_Renderer& renderer, float xPosToUse, float yPosToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;

    timePassed = SDL_GetTicks();

    // ----- LOAD SPRITE
    std::vector<std::string> tempS;
    std::vector<unsigned int> tempI;

    srand((unsigned) time(NULL));

    // ----- 0
    tempS.push_back("mario/mario_death");
    tempI.push_back(0);
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 1
    tempS.push_back("mario/mario");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 2
    tempS.push_back("mario/mario_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 3
    tempS.push_back("mario/mario_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 4
    tempS.push_back("mario/mario_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 5
    tempS.push_back("mario/mario_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 6
    tempS.push_back("mario/mario_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 7
    tempS.push_back("mario/mario"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 8
    tempS.push_back("mario/mario_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 9
    tempS.push_back("mario/mario_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 10
    tempS.push_back("mario/mario_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 11
    tempS.push_back("mario/mario_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ---------- BIG
    // ----- 12
    tempS.push_back("mario/mario1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 13
    tempS.push_back("mario/mario1_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 14
    tempS.push_back("mario/mario1_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 15
    tempS.push_back("mario/mario1_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 16
    tempS.push_back("mario/mario1_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 17
    tempS.push_back("mario/mario1_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 18
    tempS.push_back("mario/mario1_squat"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 19
    tempS.push_back("mario/mario1_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 20
    tempS.push_back("mario/mario1_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 21
    tempS.push_back("mario/mario1_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 22
    tempS.push_back("mario/mario1_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 23
    tempS.push_back("mario/mario2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 24
    tempS.push_back("mario/mario2_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 25
    tempS.push_back("mario/mario2_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 26
    tempS.push_back("mario/mario2_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 27
    tempS.push_back("mario/mario2_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 28
    tempS.push_back("mario/mario2_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 29
    tempS.push_back("mario/mario2_squat"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 30
    tempS.push_back("mario/mario2_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 31
    tempS.push_back("mario/mario2_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 32
    tempS.push_back("mario/mario2_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 33
    tempS.push_back("mario/mario2_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 34
    tempS.push_back("mario/mario2s");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 35
    tempS.push_back("mario/mario2s_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 36
    tempS.push_back("mario/mario2s_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 37
    tempS.push_back("mario/mario2s_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 38
    tempS.push_back("mario/mario2s_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 39
    tempS.push_back("mario/mario2s_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 40
    tempS.push_back("mario/mario2s_squat"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 41
    tempS.push_back("mario/mario2s_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 42
    tempS.push_back("mario/mario2s_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 43
    tempS.push_back("mario/mario2s_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 44
    tempS.push_back("mario/mario2s_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 45
    tempS.push_back("mario/mario_s0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 46
    tempS.push_back("mario/mario_s0_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 47
    tempS.push_back("mario/mario_s0_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 48
    tempS.push_back("mario/mario_s0_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 49
    tempS.push_back("mario/mario_s0_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 50
    tempS.push_back("mario/mario_s0_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 51
    tempS.push_back("mario/mario_s0"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 52
    tempS.push_back("mario/mario_s0_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 53
    tempS.push_back("mario/mario_s0_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 54
    tempS.push_back("mario/mario_s0_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 55
    tempS.push_back("mario/mario_s0_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- 56
    tempS.push_back("mario/mario_s1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 57
    tempS.push_back("mario/mario_s1_move0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 58
    tempS.push_back("mario/mario_s1_move1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 59
    tempS.push_back("mario/mario_s1_move2");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 60
    tempS.push_back("mario/mario_s1_jump");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 61
    tempS.push_back("mario/mario_s1_st");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 62
    tempS.push_back("mario/mario_s1"); // SQUAT
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 63
    tempS.push_back("mario/mario_s1_underwater0");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 64
    tempS.push_back("mario/mario_s1_underwater1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 65
    tempS.push_back("mario/mario_s1_end");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
    // ----- 66
    tempS.push_back("mario/mario_s1_end1");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();

    // ----- LOAD SPRITE

    // ----- 67
    tempS.push_back("mario/mario_lvlup");
    mario.createNew(renderer, tempS, tempI, true);
    tempS.clear();
}

/* ******************************************** */

void Player::Update()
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

    if (powerLVL == 2)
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
    if (!CCore::getMap().getUnderWater())
    {
        if (jumpState == 1)
        {
            updateYPos(-(int) currentJumpSpeed);
            currentJumpDistance += (int) currentJumpSpeed;

            currentJumpSpeed *=
                (currentJumpDistance / jumpDistance > 0.75f ? 0.972f : 0.986f);

            if (currentJumpSpeed < 2.5f)
            {
                currentJumpSpeed = 2.5f;
            }

            if (!CCFG::keySpace && currentJumpDistance > 64 && !springJump)
            {
                jumpDistance = 16;
                currentJumpDistance = 0;
                currentJumpSpeed = 2.5f;
            }

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = 2;
            }
        }
        else
        {
            if (onPlatformID == -1)
            {
                onPlatformID = CCore::getMap().checkCollisionWithPlatform(
                    (int) xPos, (int) yPos, getHitBoxX(), getHitBoxY());
                if (onPlatformID >= 0)
                {
                    if (CCore::getMap().checkCollisionLB(
                            (int) (xPos - CCore::getMap().getXPos() + 2),
                            (int) yPos + 2,
                            getHitBoxY(),
                            true)
                        || CCore::getMap().checkCollisionRB(
                            (int) (xPos - CCore::getMap().getXPos() - 2),
                            (int) yPos + 2,
                            getHitBoxX(),
                            getHitBoxY(),
                            true))
                    {
                        onPlatformID = -1;
                        resetJump();
                    }
                    else
                    {
                        yPos = (float) CCore::getMap()
                                   .getPlatform(onPlatformID)
                                   ->getYPos()
                               - getHitBoxY();
                        resetJump();
                        CCore::getMap().getPlatform(onPlatformID)->turnON();
                    }
                }
            }
            else
            {
                onPlatformID = CCore::getMap().checkCollisionWithPlatform(
                    (int) xPos, (int) yPos, getHitBoxX(), getHitBoxY());
            }

            if (onPlatformID >= 0)
            {
                if (CCore::getMap().checkCollisionLB(
                        (int) (xPos - CCore::getMap().getXPos() + 2),
                        (int) yPos + 2,
                        getHitBoxY(),
                        true)
                    || CCore::getMap().checkCollisionRB(
                        (int) (xPos - CCore::getMap().getXPos() - 2),
                        (int) yPos + 2,
                        getHitBoxX(),
                        getHitBoxY(),
                        true))
                {
                    onPlatformID = -1;
                    resetJump();
                }
                else
                {
                    yPos += CCore::getMap().getPlatform(onPlatformID)->getMoveY();
                    CCore::getMap().getPlatform(onPlatformID)->moveY();
                    //if(moveSpeed == 0)
                    CCore::getMap().setXPos(
                        CCore::getMap().getXPos()
                        - CCore::getMap().getPlatform(onPlatformID)->getMoveX());

                    jumpState = 0;
                }
            }
            else if (!CCore::getMap().checkCollisionLB(
                         (int) (xPos - CCore::getMap().getXPos() + 2),
                         (int) yPos + 2,
                         getHitBoxY(),
                         true)
                     && !CCore::getMap().checkCollisionRB(
                         (int) (xPos - CCore::getMap().getXPos() - 2),
                         (int) yPos + 2,
                         getHitBoxX(),
                         getHitBoxY(),
                         true))
            {
                if (nextFallFrameID > 0)
                {
                    --nextFallFrameID;
                }
                else
                {
                    currentFallingSpeed *= 1.05f;

                    if (currentFallingSpeed > startJumpSpeed)
                    {
                        currentFallingSpeed = startJumpSpeed;
                    }

                    updateYPos((int) currentFallingSpeed);
                }

                jumpState = 2;

                setMarioSpriteID(5);
            }
            else if (jumpState == 2)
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
        if (nextBubbleTime + 685 < SDL_GetTicks())
        {
            CCore::getMap().addBubble(
                (int) (xPos - CCore::getMap().getXPos()
                       + (moveDirection ? getHitBoxX() - rand() % 8 : rand() % 8)),
                (int) yPos + 4);
            nextBubbleTime = SDL_GetTicks() + rand() % 715;
        }

        if (jumpState == 1)
        {
            if (yPos > CCFG::GAME_HEIGHT - 12 * 32 - 16)
            {
                updateYPos(-2);
                currentJumpDistance += 2;

                swimingAnimation();

                if (jumpDistance <= currentJumpDistance)
                {
                    jumpState = 2;
                    currentJumpDistance = 0;
                    nextFallFrameID = 4;
                }
            }
            else
            {
                jumpState = 2;
                nextFallFrameID = 14;
                currentJumpDistance = 0;
            }
        }
        else
        {
            if (!CCore::getMap().checkCollisionLB(
                    (int) (xPos - CCore::getMap().getXPos() + 2),
                    (int) yPos + 2,
                    getHitBoxY(),
                    true)
                && !CCore::getMap().checkCollisionRB(
                    (int) (xPos - CCore::getMap().getXPos() - 2),
                    (int) yPos + 2,
                    getHitBoxX(),
                    getHitBoxY(),
                    true))
            {
                if (nextFallFrameID > 0)
                {
                    --nextFallFrameID;
                }
                else
                {
                    if (currentJumpDistance < 32)
                    {
                        updateYPos(1);
                        ++currentJumpDistance;
                    }
                    else
                    {
                        updateYPos(2);
                    }
                }

                jumpState = 2;

                swimingAnimation();
            }
            else if (jumpState == 2)
            {
                resetJump();
            }
        }
    }
}

void Player::movePlayer()
{
    if (move && !changeMoveDirection && (!squat || powerLVL == 0))
    {
        if (moveSpeed > currentMaxMove)
        {
            --moveSpeed;
        }
        else if (SDL_GetTicks() - (100 + 35 * moveSpeed) >= timePassed
                 && moveSpeed < currentMaxMove)
        {
            ++moveSpeed;
            timePassed = SDL_GetTicks();
        }
        else if (moveSpeed == 0)
        {
            moveSpeed = 1;
        }
    }
    else
    {
        if (SDL_GetTicks()
                    - (50
                       + 15 * (currentMaxMove - moveSpeed)
                             * (squat && powerLVL > 0 ? 6 : 1))
                > timePassed
            && moveSpeed != 0)
        {
            --moveSpeed;
            timePassed = SDL_GetTicks();
            if (jumpState == 0 && !CCore::getMap().getUnderWater())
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
        else if (!changeMoveDirection && jumpState == 0 && move)
        {
            moveAnimation();
        }
        // ----- SPRITE ANIMATION
    }
    else if (jumpState == 0)
    {
        setMarioSpriteID(1);
        updateXPos(0);
    }
    else
    {
        updateXPos(0);
    }

    if (squat && !CCore::getMap().getUnderWater() && powerLVL > 0)
    {
        setMarioSpriteID(7);
    }
}

/* ******************************************** */

void Player::powerUPAnimation()
{
    if (inLevelDownAnimation)
    {
        if (inLevelAnimationFrameID % 15 < 5)
        {
            spriteID = 12;
            if (inLevelAnimationFrameID != 0 && inLevelAnimationFrameID % 15 == 0)
            {
                yPos += 16;
                xPos -= 4;
            }
        }
        else if (inLevelAnimationFrameID % 15 < 10)
        {
            spriteID = 67;
            if (inLevelAnimationFrameID % 15 == 5)
            {
                yPos += 16;
                xPos += 1;
            }
        }
        else
        {
            spriteID = 1;
            if (inLevelAnimationFrameID % 15 == 10)
            {
                yPos -= 32;
                xPos += 3;
            }
        }

        ++inLevelAnimationFrameID;
        if (inLevelAnimationFrameID > 59)
        {
            inLevelAnimation = false;
            yPos += 32;
            if (jumpState != 0)
            {
                setMarioSpriteID(5);
            }
        }
    }
    else if (powerLVL == 1)
    {
        if (inLevelAnimationFrameID % 15 < 5)
        {
            spriteID = 1;
            if (inLevelAnimationFrameID != 0 && inLevelAnimationFrameID % 15 == 0)
            {
                yPos += 32;
                xPos += 4;
            }
        }
        else if (inLevelAnimationFrameID % 15 < 10)
        {
            spriteID = 67;
            if (inLevelAnimationFrameID % 15 == 5)
            {
                yPos -= 16;
                xPos -= 3;
            }
        }
        else
        {
            spriteID = 12;
            if (inLevelAnimationFrameID % 15 == 10)
            {
                yPos -= 16;
                xPos -= 1;
            }
        }

        ++inLevelAnimationFrameID;
        if (inLevelAnimationFrameID > 59)
        {
            inLevelAnimation = false;
            if (jumpState != 0)
            {
                setMarioSpriteID(5);
            }
        }
    }
    else if (powerLVL == 2)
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
            if (jumpState != 0)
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
    if (SDL_GetTicks() - 65 + moveSpeed * 4 > moveAnimationTime)
    {
        moveAnimationTime = SDL_GetTicks();
        if (spriteID >= 4 + 11 * powerLVL)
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
    if (SDL_GetTicks() - 105 > moveAnimationTime)
    {
        moveAnimationTime = SDL_GetTicks();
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
    moveAnimationTime = SDL_GetTicks();
    timePassed = SDL_GetTicks();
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
    if (powerLVL == 2)
    {
        if (nextFireBallFrameID <= 0)
        {
            CCore::getMap().addPlayerFireBall(
                (int) (xPos - CCore::getMap().getXPos()
                       + (moveDirection ? getHitBoxX() : -32)),
                (int) (yPos + getHitBoxY() / 2),
                !moveDirection);
            nextFireBallFrameID = 16;
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cFIREBALL);
        }
    }
}

/* ******************************************** */

void Player::jump()
{
    if (CCore::getMap().getUnderWater())
    {
        startJump(1);
        nextBubbleTime -= 65;
    }
    else if (jumpState == 0)
    {
        startJump(4);
    }
}

void Player::startJump(int h)
{
    currentJumpSpeed = startJumpSpeed;
    jumpDistance = 32 * h + 24.0f;
    currentJumpDistance = 0;

    if (!CCore::getMap().getUnderWater())
    {
        setMarioSpriteID(5);
    }
    else
    {
        if (jumpState == 0)
        {
            moveAnimationTime = SDL_GetTicks();
            setMarioSpriteID(8);
            swimingAnimation();
        }
        CCFG::getMusic().PlayChunk(CCFG::getMusic().cSWIM);
    }

    if (h > 1)
    {
        if (powerLVL == 0)
        {
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cJUMP);
        }
        else
        {
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cJUMPBIG);
        }
    }

    jumpState = 1;
}

void Player::resetJump()
{
    jumpState = 0;
    jumpDistance = 0;
    currentJumpDistance = 0;
    currentFallingSpeed = 2.7f;
    nextFallFrameID = 0;
    springJump = false;
}

/* ******************************************** */

void Player::updateXPos(int n)
{
    checkCollisionBot(n, 0);
    checkCollisionCenter(n, 0);
    if (n > 0)
    {
        if (!CCore::getMap().checkCollisionRB(
                (int) (xPos - CCore::getMap().getXPos() + n),
                (int) yPos - 2,
                getHitBoxX(),
                getHitBoxY(),
                true)
            && !CCore::getMap().checkCollisionRT(
                (int) (xPos - CCore::getMap().getXPos() + n),
                (int) yPos + 2,
                getHitBoxX(),
                true)
            && (powerLVL == 0 ? true
                              : (!CCore::getMap().checkCollisionRC(
                                    (int) (xPos - CCore::getMap().getXPos() + n),
                                    (int) yPos,
                                    getHitBoxX(),
                                    getHitBoxY() / 2,
                                    true))))
        {
            if (xPos >= 416 && CCore::getMap().getMoveMap())
            {
                CCore::getMap().moveMap(-n, 0);
            }
            else
            {
                xPos += n;
            }
        }
        else
        {
            updateXPos(n - 1);
            if (moveSpeed > 1 && jumpState == 0)
                --moveSpeed;
        }
    }
    else if (n < 0)
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) (xPos - CCore::getMap().getXPos() + n),
                (int) yPos - 2,
                getHitBoxY(),
                true)
            && !CCore::getMap().checkCollisionLT(
                (int) (xPos - CCore::getMap().getXPos() + n), (int) yPos + 2, true)
            && (powerLVL == 0 ? true
                              : (!CCore::getMap().checkCollisionLC(
                                    (int) (xPos - CCore::getMap().getXPos() + n),
                                    (int) yPos,
                                    getHitBoxY() / 2,
                                    true))))
        {
            if (xPos <= 192 && CCore::getMap().getXPos()
                && CCore::getMap().getMoveMap() && CCFG::canMoveBackward)
            {
                CCore::getMap().moveMap(-n, 0);
            }
            else if (xPos - CCore::getMap().getXPos() + n >= 0 && xPos >= 0)
            {
                xPos += n;
            }
            else if (CCFG::canMoveBackward && xPos >= 0)
            {
                updateXPos(n + 1);
            }
        }
        else
        {
            updateXPos(n + 1);
            if (moveSpeed > 1 && jumpState == 0)
                --moveSpeed;
        }
    }
}

void Player::updateYPos(int n)
{
    bool left, right;

    if (n > 0)
    {
        left = CCore::getMap().checkCollisionLB(
            (int) (xPos - CCore::getMap().getXPos() + 2),
            (int) yPos + n,
            getHitBoxY(),
            true);
        right = CCore::getMap().checkCollisionRB(
            (int) (xPos - CCore::getMap().getXPos() - 2),
            (int) yPos + n,
            getHitBoxX(),
            getHitBoxY(),
            true);

        if (!left && !right)
        {
            yPos += n;
        }
        else
        {
            if (jumpState == 2)
            {
                jumpState = 0;
            }
            updateYPos(n - 1);
        }
    }
    else if (n < 0)
    {
        left = CCore::getMap().checkCollisionLT(
            (int) (xPos - CCore::getMap().getXPos() + 2), (int) yPos + n, false);
        right = CCore::getMap().checkCollisionRT(
            (int) (xPos - CCore::getMap().getXPos() - 2),
            (int) yPos + n,
            getHitBoxX(),
            false);

        if (CCore::getMap().checkCollisionWithPlatform((int) xPos, (int) yPos, 0, 0)
                >= 0
            || CCore::getMap().checkCollisionWithPlatform(
                   (int) xPos, (int) yPos, getHitBoxX(), 0)
                   >= 0)
        {
            jumpState = 2;
        }
        else if (!left && !right)
        {
            yPos += n;
        }
        else
        {
            if (jumpState == 1)
            {
                if (!left && right)
                {
                    Vector2 rt =
                        getBlockRT(xPos - CCore::getMap().getXPos(), yPos + n);

                    if (!CCore::getMap()
                             .getBlock(CCore::getMap()
                                           .getMapBlock(rt.getX(), rt.getY())
                                           ->getBlockID())
                             ->getVisible())
                    {
                        if (CCore::getMap().blockUse(
                                rt.getX(),
                                rt.getY(),
                                CCore::getMap()
                                    .getMapBlock(rt.getX(), rt.getY())
                                    ->getBlockID(),
                                0))
                        {
                            jumpState = 2;
                        }
                        else
                        {
                            yPos += n;
                        }
                    }
                    else if ((int) (xPos + getHitBoxX() - CCore::getMap().getXPos())
                                 % 32
                             <= 8)
                    {
                        updateXPos((int) -(
                            (int) (xPos + getHitBoxX() - CCore::getMap().getXPos())
                            % 32));
                    }
                    else if (CCore::getMap()
                                 .getBlock(CCore::getMap()
                                               .getMapBlock(rt.getX(), rt.getY())
                                               ->getBlockID())
                                 ->getUse())
                    {
                        if (CCore::getMap().blockUse(
                                rt.getX(),
                                rt.getY(),
                                CCore::getMap()
                                    .getMapBlock(rt.getX(), rt.getY())
                                    ->getBlockID(),
                                0))
                        {
                            jumpState = 2;
                        }
                        else
                        {
                            yPos += n;
                        }
                    }
                    else
                    {
                        jumpState = 2;
                    }
                }
                else if (left && !right)
                {
                    Vector2 lt =
                        getBlockLT(xPos - CCore::getMap().getXPos(), yPos + n);
                    if (!CCore::getMap()
                             .getBlock(CCore::getMap()
                                           .getMapBlock(lt.getX(), lt.getY())
                                           ->getBlockID())
                             ->getVisible())
                    {
                        if (CCore::getMap().blockUse(
                                lt.getX(),
                                lt.getY(),
                                CCore::getMap()
                                    .getMapBlock(lt.getX(), lt.getY())
                                    ->getBlockID(),
                                0))
                        {
                            jumpState = 2;
                        }
                        else
                        {
                            yPos += n;
                        }
                    }
                    else if ((int) (xPos - CCore::getMap().getXPos()) % 32 >= 24)
                    {
                        updateXPos(
                            (int) (32
                                   - (int) (xPos - CCore::getMap().getXPos()) % 32));
                    }
                    else if (CCore::getMap()
                                 .getBlock(CCore::getMap()
                                               .getMapBlock(lt.getX(), lt.getY())
                                               ->getBlockID())
                                 ->getUse())
                    {
                        if (CCore::getMap().blockUse(
                                lt.getX(),
                                lt.getY(),
                                CCore::getMap()
                                    .getMapBlock(lt.getX(), lt.getY())
                                    ->getBlockID(),
                                0))
                        {
                            jumpState = 2;
                        }
                        else
                        {
                            yPos += n;
                        }
                    }
                    else
                    {
                        jumpState = 2;
                    }
                }
                else
                {
                    if ((int) (xPos + getHitBoxX() - CCore::getMap().getXPos()) % 32
                        > 32 - (int) (xPos - CCore::getMap().getXPos()) % 32)
                    {
                        Vector2 rt =
                            getBlockRT(xPos - CCore::getMap().getXPos(), yPos + n);

                        if (CCore::getMap()
                                .getBlock(CCore::getMap()
                                              .getMapBlock(rt.getX(), rt.getY())
                                              ->getBlockID())
                                ->getUse())
                        {
                            if (CCore::getMap().blockUse(
                                    rt.getX(),
                                    rt.getY(),
                                    CCore::getMap()
                                        .getMapBlock(rt.getX(), rt.getY())
                                        ->getBlockID(),
                                    0))
                            {
                                jumpState = 2;
                            }
                        }
                        else
                        {
                            jumpState = 2;
                        }
                    }
                    else
                    {
                        Vector2 lt =
                            getBlockLT(xPos - CCore::getMap().getXPos(), yPos + n);

                        if (CCore::getMap()
                                .getBlock(CCore::getMap()
                                              .getMapBlock(lt.getX(), lt.getY())
                                              ->getBlockID())
                                ->getUse())
                        {
                            if (CCore::getMap().blockUse(
                                    lt.getX(),
                                    lt.getY(),
                                    CCore::getMap()
                                        .getMapBlock(lt.getX(), lt.getY())
                                        ->getBlockID(),
                                    0))
                            {
                                jumpState = 2;
                            }
                        }
                        else
                        {
                            jumpState = 2;
                        }
                    }
                }
            }

            updateYPos(n + 1);
        }
    }

    if ((int) yPos % 2 == 1)
    {
        yPos += 1;
    }

    if (!CCore::getMap().getInEvent() && yPos - getHitBoxY() > CCFG::GAME_HEIGHT)
    {
        CCore::getMap().playerDeath(false, true);
        yPos = -80;
    }
}

/* ******************************************** */

bool Player::checkCollisionBot(int nX, int nY)
{
    Vector2 lt = getBlockLB(xPos - CCore::getMap().getXPos() + nX, yPos + nY);

    if (CCore::getMap()
            .getBlock(
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
            ->getUse())
    {
        CCore::getMap().blockUse(
            lt.getX(),
            lt.getY(),
            CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
            1);
    }

    lt = getBlockRB(xPos - CCore::getMap().getXPos() + nX, yPos + nY);

    if (CCore::getMap()
            .getBlock(
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
            ->getUse())
    {
        CCore::getMap().blockUse(
            lt.getX(),
            lt.getY(),
            CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
            1);
    }

    return true;
}

bool Player::checkCollisionCenter(int nX, int nY)
{
    if (powerLVL == 0)
    {
        Vector2 lt = getBlockLC(xPos - CCore::getMap().getXPos() + nX, yPos + nY);

        if (CCore::getMap()
                .getBlock(
                    CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
                ->getUse())
        {
            CCore::getMap().blockUse(
                lt.getX(),
                lt.getY(),
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
                2);
        }

        lt = getBlockRC(xPos - CCore::getMap().getXPos() + nX, yPos + nY);

        if (CCore::getMap()
                .getBlock(
                    CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
                ->getUse())
        {
            CCore::getMap().blockUse(
                lt.getX(),
                lt.getY(),
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
                2);
        }
    }
    else
    {
        Vector2 lt = getBlockLC(xPos - CCore::getMap().getXPos() + nX,
                                yPos + nY + (powerLVL > 0 ? 16 : 0));

        if (CCore::getMap()
                .getBlock(
                    CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
                ->getUse())
        {
            CCore::getMap().blockUse(
                lt.getX(),
                lt.getY(),
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
                2);
        }

        lt = getBlockRC(xPos - CCore::getMap().getXPos() + nX,
                        yPos + nY + (powerLVL > 0 ? 16 : 0));

        if (CCore::getMap()
                .getBlock(
                    CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
                ->getUse())
        {
            CCore::getMap().blockUse(
                lt.getX(),
                lt.getY(),
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
                2);
        }

        lt = getBlockLC(xPos - CCore::getMap().getXPos() + nX,
                        yPos + nY - (powerLVL > 0 ? 16 : 0));

        if (CCore::getMap()
                .getBlock(
                    CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
                ->getUse())
        {
            CCore::getMap().blockUse(
                lt.getX(),
                lt.getY(),
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
                2);
        }

        lt = getBlockRC(xPos - CCore::getMap().getXPos() + nX,
                        yPos + nY - (powerLVL > 0 ? 16 : 0));

        if (CCore::getMap()
                .getBlock(
                    CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID())
                ->getUse())
        {
            CCore::getMap().blockUse(
                lt.getX(),
                lt.getY(),
                CCore::getMap().getMapBlock(lt.getX(), lt.getY())->getBlockID(),
                2);
        }
    }

    return true;
}

/* ******************************************** */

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

/* ******************************************** */

void Player::Draw(SDL_Renderer& renderer)
{
    if (!inLevelDownAnimation || CCore::getMap().getInEvent())
    {
        mario[getMarioSpriteID()]->getTexture()->Draw(
            renderer,
            (int) xPos,
            (int) yPos + (CCore::getMap().getInEvent() ? 0 : 2),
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
            mario[getMarioSpriteID()]->getTexture()->Draw(
                renderer,
                (int) xPos,
                (int) yPos + (CCore::getMap().getInEvent() ? 0 : 2),
                !moveDirection);
        }
    }
}

/* ******************************************** */

int Player::getMarioSpriteID()
{
    if (starEffect && !inLevelAnimation
        && CCFG::getMM().getViewID() == CCFG::getMM().eGame)
    {
        if (unKillAbleTimeFrameID <= 0)
        {
            starEffect = unKillAble = false;
        }

        if (unKillAbleTimeFrameID == 35)
        {
            CCFG::getMusic().changeMusic(true, true);
        }

        ++unKillAbleFrameID;

        --unKillAbleTimeFrameID;

        if (unKillAbleTimeFrameID < 90)
        {
            if (unKillAbleFrameID < 5)
            {
                return powerLVL < 1    ? spriteID + 44
                       : powerLVL == 2 ? spriteID
                                       : spriteID + 11;
            }
            else if (unKillAbleFrameID < 10)
            {
                return powerLVL < 1    ? spriteID + 55
                       : powerLVL == 2 ? spriteID + 11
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
                return powerLVL < 1    ? spriteID + 44
                       : powerLVL == 2 ? spriteID
                                       : spriteID + 11;
            }
            else if (unKillAbleFrameID < 40)
            {
                return powerLVL < 1    ? spriteID + 55
                       : powerLVL == 2 ? spriteID + 11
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
    spriteID = id + 11 * powerLVL;
}

int Player::getHitBoxX()
{
    return powerLVL == 0 ? smallX : bigX;
}

int Player::getHitBoxY()
{
    return powerLVL == 0 ? smallY : squat ? 44 : bigY;
}

/* ******************************************** */

void Player::addCoin()
{
    ++coins;
    score += 100;
}

/* ******************************************** */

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

/* ******************************************** */

bool Player::getInLevelAnimation()
{
    return inLevelAnimation;
}

void Player::setInLevelAnimation(bool inLevelAnimationToUse)
{
    inLevelAnimation = inLevelAnimationToUse;
}

int Player::getXPos()
{
    return (int) xPos;
}

void Player::setXPos(float xPosToUse)
{
    xPos = xPosToUse;
}

int Player::getYPos()
{
    return (int) yPos;
}

int Player::getPowerLVL()
{
    return powerLVL;
}

void Player::setPowerLVL(int powerLVLToUse)
{
    if (powerLVLToUse <= 2)
    {
        if (powerLVL < powerLVLToUse)
        {
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cMUSHROOMMEAT);
            setScore(getScore() + 1000);
            CCore::getMap().addPoints(
                (int) (xPos - CCore::getMap().getXPos() + getHitBoxX() / 2),
                (int) yPos + 16,
                "1000",
                8,
                16);
            inLevelAnimation = true;
            inLevelAnimationFrameID = 0;
            inLevelDownAnimationFrameID = 0;
            inLevelDownAnimation = false;
            powerLVL = powerLVLToUse;
        }
        else if (powerLVL > 0)
        {
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cSHRINK);
            inLevelDownAnimation = true;
            inLevelDownAnimationFrameID = 180;
            inLevelAnimation = true;
            inLevelAnimationFrameID = 0;
            powerLVL = 0;
            unKillAble = true;
        }
    }
    else
    {
        ++numOfLives;
        CCore::getMap().addPoints(
            (int) (xPos - CCore::getMap().getXPos() + getHitBoxX() / 2),
            (int) yPos + 16,
            "1UP",
            10,
            14);
        CCFG::getMusic().PlayChunk(CCFG::getMusic().cONEUP);
    }
}

void Player::resetPowerLVL()
{
    powerLVL = 0;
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
    if (starEffectToUse && starEffect != starEffectToUse)
    {
        CCFG::getMusic().PlayMusic(CCFG::getMusic().mSTAR);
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

int Player::getJumpState()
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

void Player::setYPos(float yPosToUse)
{
    yPos = yPosToUse;
}

bool Player::getSquat()
{
    return squat;
}

void Player::setSquat(bool squatToUse)
{
    if (squatToUse && squat != squatToUse)
    {
        if (powerLVL > 0)
        {
            yPos += 20;
        }
        squat = squatToUse;
    }
    else if (squat != squatToUse && !CCore::getMap().getUnderWater())
    {
        if (powerLVL > 0)
        {
            yPos -= 20;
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
    return mario[1 + 11 * powerLVL];
}

CIMG* Player::getMarioLVLUP()
{
    return marioLVLUP;
}