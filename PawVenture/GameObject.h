#pragma once
#include <SFML/Graphics.hpp>
#include "Cat.h"
#include "Globals.h"

class GameObject {
protected:
    sf::Texture texture;
    sf::Sprite sprite;
    bool active;

public:
    GameObject();
    virtual ~GameObject() = default; // Required for safe polymorphic deletion

    // Pure virtual interface (Abstraction)
    virtual void update(float dt, float currentSpeed) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual sf::FloatRect getBounds() const = 0;
    virtual void onCollide(Cat& cat, GameplayStats& stats) = 0;

    bool isActive() const;
    void deactivate();
};