#pragma once
#include "Collectible.h"

class FishBonus : public Collectible {
public:
    FishBonus(float spawnX, float spawnY);
    void onCollide(Cat& cat, GameplayStats& stats) override;
};