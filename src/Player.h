#pragma once

#include "Sprite.h"
#include "Vector2.h"
#include <vector>
#include <string>

class Player
{
private:
    // ----- Method
    void movePlayer();

    bool checkCollisionBot(int nX, int nY);
    bool checkCollisionCenter(int nX, int nY);

    Vector2* getBlockLB(float nX, float nY);
    Vector2* getBlockRB(float nX, float nY);

    Vector2* getBlockLC(float nX, float nY);
    Vector2* getBlockRC(float nX, float nY);

    Vector2* getBlockLT(float nX, float nY);
    Vector2* getBlockRT(float nX, float nY);

public:
    Player(SDL_Renderer* rR, float fXPosToUse, float fYPosToUse);
    ~Player();

    void Draw(SDL_Renderer* rR);
    void Update();

    void playerPhysics();

    void updateXPos(int iN);
    void updateYPos(int iN);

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
    void startJump(int iH);
    void resetJump();
    // ----- JUMP

    void setMarioSpriteID(int iID);
    int getMarioSpriteID();

    int getHitBoxX();
    int getHitBoxY();

    // ----- get & set -----

    bool getInLevelAnimation();
    void setInLevelAnimation(bool inLevelAnimationToUse);

    int getXPos();
    void setXPos(float fXPosToUse);
    int getYPos();
    void setYPos(float fYPosToUse);

    int getPowerLVL();
    void setPowerLVL(int powerLVLToUse);
    void resetPowerLVL();

    bool getUnkillAble();

    int getNumOfLives();
    void setNumOfLives(int iNumOfLivesToUse);

    bool getStarEffect();
    void setStarEffect(bool starEffectToUse);

    int getMoveSpeed();
    bool getMove();
    bool getMoveDirection();
    void setNextFallFrameID(int nextFallFrameIDToUse);
    void setCurrentJumpSpeed(float currentJumpSpeedToUse);
    void setMoveSpeed(int moveSpeedToUse);

    int getJumpState();

    bool getSquat();
    void setSquat(bool bSquatToUse);

    CIMG* getMarioLVLUP();
    Sprite* getMarioSprite();

    void addCoin();

    unsigned int getScore();
    void setScore(unsigned int iScoreToUse);
    void addComboPoints();
    int getComboPoints();
    unsigned int getCoins();
    void setCoins(unsigned int iCoinsToUse);

    void setSpringJump(bool springJumpToUse);

private:
    std::vector<Sprite*> sMario;
    int iSpriteID;
    unsigned int iMoveAnimationTime;

    CIMG* tMarioLVLUP;

    float fXPos, fYPos;
    int iNumOfLives;

    bool unKillAble;
    bool starEffect;

    int unKillAbleTimeFrameID;
    int unKillAbleFrameID;

    bool inLevelDownAnimation;
    int inLevelDownAnimationFrameID;

    unsigned int iScore;
    unsigned int iCoins;

    int iComboPoints, iFrameID;

    // ----- LVL UP

    int powerLVL;
    // -- LEVEL CHANGE ANIMATION
    bool inLevelAnimation;
    bool inLevelAnimationType; // -- true = UP, false = DOWN

    int inLevelAnimationFrameID;

    // ----- LVL UP
    // ----- MOVE

    bool moveDirection; // true = LEFT, false = RIGHT
    bool bMove;
    bool changeMoveDirection;
    bool newMoveDirection;

    static const int maxMove = 4;
    int currentMaxMove;
    int moveSpeed;
    unsigned int iTimePassed;

    bool bSquat;

    int onPlatformID;

    // ----- MOVE
    // ----- JUMP

    int jumpState;

    float startJumpSpeed;
    float currentJumpSpeed;
    float jumpDistance;
    float currentJumpDistance;

    float currentFallingSpeed;

    bool springJump;

    // ----- JUMP
    // ----- BUBBLE

    unsigned int nextBubbleTime;
    int nextFallFrameID;

    const static int iSmallX = 24, iSmallY = 32;
    const static int iBigX = 32, iBigY = 64;

    int nextFireBallFrameID;
};
