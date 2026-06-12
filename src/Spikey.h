#pragma once

#include "Minion.h"

class Spikey final : public Minion
{
private:
public:
    Spikey(PointF posToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void landed() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
};
