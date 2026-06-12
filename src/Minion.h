#pragma once

#include "header.h"
#include "CFG.h"
#include "IMG.h"
#include "Grid.h"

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

    // ----- Called by updateXPos when blocked; default turns around
    virtual void hitWall();

    virtual bool updateMinion();
    virtual void minionPhysics();

    // ----- Called by minionPhysics whenever the minion is standing on ground
    virtual void landed();

    virtual void collisionEffect();

    virtual void minionDeathAnimation();

    void physicsState1();
    void physicsState2();

    void spawn();
    void startJump(int h);
    void resetJump();

    // ----- COLLISON

    virtual void collisionWithPlayer(bool TOP);

    // ----- Standard enemy reaction: the star effect kills the minion, a hit
    //       from above calls stomped(), any other contact calls sideHit()
    void standardPlayerCollision(bool TOP);
    virtual void stomped();
    virtual void sideHit();

    // ----- Bounce the player off this minion's head and award stomp points
    void rewardStomp(int stompPoints, bool liftPlayer);

    // ----- Shell handling shared by Koppa and Beetle: a stomp stops or kicks
    //       the shell, side contact kicks a stopped shell and kills otherwise
    void stompShell();
    void sideHitShell();

    virtual void points(int points);

    virtual void collisionWithAnotherUnit(); // -- PLAYERFIREBALL

    virtual void lockMinion();

    // ----- get & set -----
    int getBloockID();
    void setBlockID(int blockIDToUse);
    int getMinionState();

    virtual void setMinionState(int minionStateToUse);
    virtual bool getPowerUP();

    PointF getPos() const { return pos; }
    void setPos(PointF posToUse) { pos = posToUse; }

    Rect getHitBox();

    // ----- xPos in screen coordinates (map scroll applied)
    int screenX() const;

    int minionState = 0;

    bool killOtherUnits = false;

    int blockID;
    PointF pos;
    int hitBoxX = Grid::TileSize, hitBoxY = Grid::TileSize;
    bool minionSpawned = false;
    bool collisionOnlyWithPlayer = false;

    int deadTime = -1;

    bool onAnotherMinion = false;

    // ----- true = LEFT, false = RIGHT
    bool moveDirection = true;
    int moveSpeed = 1;

    JumpState jumpState = JumpState::Grounded;

    float startJumpSpeed = 6.65f;
    float currentJumpSpeed = 0;
    float jumpDistance = 0;
    float currentJumpDistance = 0;
    float jumpDistanceBonus = 16.0f; // extra arc distance on top of TileSize * h
    float currentFallingSpeed = 2.2f;
    float fallAcceleration = 1.06f; // per-frame fall-speed multiplier
};
