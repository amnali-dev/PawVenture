#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "GameObject.h"

class Obstacles : public GameObject
{
protected:
    sf::Texture obstacles_texture;
    int obstacle_speed;
    int random_obstacle;
    float hitboxPadding;

public:
    Obstacles(float padding = 8.f);
    Obstacles(const Obstacles& ob);
    Obstacles& operator=(const Obstacles& obstacle);
    virtual ~Obstacles() = default;

    sf::Sprite obstacles_sprite;

    // Your teammate's original methods
    void moveLeft(sf::Time& dt);
    bool isPlatform();

    // GameObject interface methods (from Obstacle.h)
    void update(float dt, float currentSpeed) override;
    void render(sf::RenderWindow& window) override;
    sf::FloatRect getBounds() const override;
    void onCollide(Cat& cat, GameplayStats& stats) override;
};