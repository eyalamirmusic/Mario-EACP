#pragma once

#include "Minion.h"

class Goombas final : public Minion
{
private:
    // ----- MinionState, 0 = Alive, 1 = Dead, -1 = Destroy
public:
    Goombas(PointF posToUse, int blockIDToUse, bool moveDirectionToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;

    void setMinionState(int minionStateToUse) override;
};
