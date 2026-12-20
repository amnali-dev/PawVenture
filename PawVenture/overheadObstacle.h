#pragma once
#include "Obstacles.h"

class OverheadObstacle : public Obstacles {
public:
    OverheadObstacle(float spawnX, float groundY);
    sf::FloatRect getBounds() const override;
    void onCollide(Cat& cat, GameplayStats& stats) override;
};