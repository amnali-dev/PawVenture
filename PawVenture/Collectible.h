#pragma once
#include "GameObject.h"

class Collectible : public GameObject {
protected:
    int pointValue;
    int coinValue;
    float baseY;
    float bobTimer;

public:
    Collectible(int points, int coins);
    virtual ~Collectible() = default;

    void update(float dt, float currentSpeed) override;
    void render(sf::RenderWindow& window) override;
    sf::FloatRect getBounds() const override;
    void onCollide(Cat& cat, GameplayStats& stats) override;
};

