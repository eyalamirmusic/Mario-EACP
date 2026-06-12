#pragma once

#include "Minion.h"

class PlayerFireBall final : public Minion
{
public:
    PlayerFireBall(PointF posToUse, bool moveDirectionToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void hitWall() override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void collisionWithAnotherUnit() override;

    void collisionEffect() override;

    void setMinionState(int minionState) override;

private:
    bool destroy = false;
    int destroyFrameID = 15;
};
