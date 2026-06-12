#pragma once

#include "header.h"
#include "Sprite.h"
#include "Vector2.h"
#include <vector>
#include <string>
#include <ea_data_structures/Pointers/OwningPointer.h>
#include <ea_data_structures/Structures/OwnedVector.h>
#include "Grid.h"

class Player
{
private:
    // ----- Method
    void movePlayer();

    bool checkCollisionBot(int nX, int nY);
    bool checkCollisionCenter(int nX, int nY);

    // ----- Both bottom corners on a solid block (map coordinates)
    bool standingOnBlock();

    // ----- Head bump: use the block, or keep rising if it gave way
    void bumpBlock(Vector2 t, int n);

    Vector2 getBlockLB(float nX, float nY);
    Vector2 getBlockRB(float nX, float nY);

    Vector2 getBlockLC(float nX, float nY);
    Vector2 getBlockRC(float nX, float nY);

    Vector2 getBlockLT(float nX, float nY);
    Vector2 getBlockRT(float nX, float nY);

public:
    // ----- Mario's power level; also the row stride into the sprite sheet
    enum class PowerLevel
    {
        Small = 0,
        Super = 1,
        Fire = 2,
    };

    Player(Renderer& renderer, float xPosToUse, float yPosToUse);

    void draw(Renderer& renderer);
    void update();

    void playerPhysics();

    void updateXPos(int n);
    void updateYPos(int n);

    void powerUPAnimation();

    // ----- MOVE
    void moveAnimation();
    void swimingAnimation();

    void startMove();
    void resetMove();
    void stopMove();
    void setMoveDirection(bool moveDirectionToUse);
    bool getChangeMoveDirection();
    void setChangeMoveDirection();

    void startRun();
    void resetRun();

    void createFireBall();
    // ----- MOVE
    // ----- JUMP
    void jump();
    void startJump(int h);
    void resetJump();
    // ----- JUMP

    void setMarioSpriteID(int id);
    int getMarioSpriteID();

    int getHitBoxX();
    int getHitBoxY();
    Rect getHitBox();

    // ----- get & set -----

    bool getInLevelAnimation();
    void setInLevelAnimation(bool inLevelAnimationToUse);

    PointF getPos() const { return pos; }
    void setPos(PointF posToUse) { pos = posToUse; }

    int getPowerLVL();
    void setPowerLVL(int powerLVLToUse);
    void resetPowerLVL();

    bool getUnkillAble();

    int getNumOfLives();
    void setNumOfLives(int numOfLivesToUse);

    bool getStarEffect();
    void setStarEffect(bool starEffectToUse);

    int getMoveSpeed();
    bool getMove();
    bool getMoveDirection();
    void setNextFallFrameID(int nextFallFrameIDToUse);
    void setCurrentJumpSpeed(float currentJumpSpeedToUse);
    void setMoveSpeed(int moveSpeedToUse);

    JumpState getJumpState();

    bool getSquat();
    void setSquat(bool squatToUse);

    CIMG* getMarioLVLUP();
    Sprite* getMarioSprite();

    void addCoin();

    unsigned int getScore();
    void setScore(unsigned int scoreToUse);
    void addComboPoints();
    int getComboPoints();
    unsigned int getCoins();
    void setCoins(unsigned int coinsToUse);

    void setSpringJump(bool springJumpToUse);

private:
    EA::OwnedVector<Sprite> mario;
    int spriteID = 1;
    unsigned int moveAnimationTime = 0;

    EA::OwningPointer<CIMG> marioLVLUP;

    PointF pos;
    int numOfLives = 3;

    bool unKillAble = false;
    bool starEffect = false;

    int unKillAbleTimeFrameID = 0;
    int unKillAbleFrameID;

    bool inLevelDownAnimation = false;
    int inLevelDownAnimationFrameID = 0;

    unsigned int score = 0;
    unsigned int coins = 0;

    int comboPoints = 1, frameID = 0;

    // ----- LVL UP

    PowerLevel powerLVL = PowerLevel::Small;
    // -- LEVEL CHANGE ANIMATION
    bool inLevelAnimation = false;

    int inLevelAnimationFrameID;

    // ----- LVL UP
    // ----- MOVE

    bool moveDirection = true; // true = LEFT, false = RIGHT
    bool move = false;
    bool changeMoveDirection = false;
    bool newMoveDirection;

    static const int maxMove = 4;
    int currentMaxMove = 4;
    int moveSpeed = 0;
    unsigned int timePassed;

    bool squat = false;

    int onPlatformID = -1;

    // ----- MOVE
    // ----- JUMP

    JumpState jumpState = JumpState::Grounded;

    float startJumpSpeed = 7.65f;
    float currentJumpSpeed;
    float jumpDistance;
    float currentJumpDistance;
    float jumpDistanceBonus = 24.0f; // extra arc distance on top of TileSize * h

    float currentFallingSpeed = 2.7f;
    float fallAcceleration = 1.05f; // per-frame fall-speed multiplier

    bool springJump = false;

    // ----- JUMP
    // ----- BUBBLE

    unsigned int nextBubbleTime = 0;
    int nextFallFrameID = 0;

    const static int smallX = 24, smallY = Grid::TileSize;
    const static int bigX = Grid::TileSize, bigY = 64;

    int nextFireBallFrameID = 8;
};
