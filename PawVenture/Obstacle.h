#pragma once
#include "GameObject.h"

class Obstacle : public GameObject {
protected:
    float hitboxPadding;

public:
    Obstacle(float padding = 8.f);
    virtual ~Obstacle() = default;

    void update(float dt, float currentSpeed) override;
    void render(sf::RenderWindow& window) override;
    sf::FloatRect getBounds() const override;
    void onCollide(Cat& cat, GameplayStats& stats) override;
};
