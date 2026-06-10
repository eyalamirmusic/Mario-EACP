#pragma once

#include "header.h"
#include "CFG.h"
#include "IMG.h"

class Minion
{
public:
    virtual ~Minion() = default;

    // ---------- Methods
    virtual void update();
    virtual void draw(Renderer& renderer, CIMG* img);

    // ----- Draws the minion, flipped vertically while in the death animation
    void drawAliveOrDead(
        Renderer& renderer, CIMG* img, int xOffset, int yOffset, bool flip);

    virtual void updateYPos(int n);
    virtual void updateXPos();

    virtual bool updateMinion();
    virtual void minionPhysics();

    virtual void collisionEffect();

    virtual void minionDeathAnimation();

    void physicsState1();
    void physicsState2();

    void spawn();
    void startJump(int h);
    void resetJump();

    // ----- COLLISON

    virtual void collisionWithPlayer(bool TOP);
    virtual void points(int points);

    virtual void collisionWithAnotherUnit(); // -- PLAYERFIREBALL

    virtual void lockMinion();

    // ----- get & set -----
    int getBloockID();
    void setBlockID(int blockIDToUse);
    int getMinionState();

    virtual void setMinionState(int minionStateToUse);
    virtual bool getPowerUP();

    int getXPos();
    int getYPos();
    void setYPos(int yPosToUse);

    Rect getHitBox();

    int minionState = 0;

    bool killOtherUnits = false;

    int blockID;
    float xPos, yPos;
    int hitBoxX = 32, hitBoxY = 32;
    bool minionSpawned = false;
    bool collisionOnlyWithPlayer = false;

    int deadTime = -1;

    bool onAnotherMinion = false;

    // ----- true = LEFT, false = RIGHT
    bool moveDirection = true;
    int moveSpeed = 1;

    int jumpState = 0;

    float startJumpSpeed = 6.65f;
    float currentJumpSpeed = 0;
    float jumpDistance = 0;
    float currentJumpDistance = 0;
    float currentFallingSpeed = 2.2f;
};
