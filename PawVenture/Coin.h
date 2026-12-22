#pragma once
#include "Collectible.h"

class Coin : public Collectible {
private:
    int current_frame;       // 0 to 7 (8 frames total)
    float coin_anim_speed;
    sf::Clock coin_anim_clock;
    bool isSpriteSheetLoaded;  //hasSpriteSheet
    //functions
    void animation();

public:
    Coin(float spawnX, float spawnY);
    void update(float dt, float currentSpeed) override;
};
