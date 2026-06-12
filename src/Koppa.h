#pragma once

#include "Minion.h"
#include "Grid.h"

class Koppa final : public Minion
{
public:
    Koppa(PointF posToUse,
          int minionStateToUse,
          bool moveDirectionToUse,
          int blockIDToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;
    void updateXPos() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
    void sideHit() override;
    void collisionEffect() override;

    void setMinionState(int minionStateToUse) override;

    void setMinion();

private:
    // ----- MinionState, 0 & 3 = Alive with wings, 1 = Alive, 2 = Dead, 4 = Dead animation, -1 = Destroy

    int distance = 7 * Grid::TileSize;
    bool flyDirection; // -- minionState 3
};
