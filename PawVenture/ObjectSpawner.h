#pragma once
#include <vector>
#include <memory>
#include <random>
#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "Cat.h"
#include "Globals.h"

class ObjectSpawner {
private:
    std::vector<std::unique_ptr<GameObject>> objects;
    float spawnTimer;
    float spawnInterval;
    float elapsedTime;
    float speedMultiplier;
    std::mt19937 rng;

    sf::FloatRect getCatHitbox(const Cat& cat) const;
    void spawnNextWave();

public:
    ObjectSpawner();

    void update(float dt, float baseSpeed, Cat& cat, GameplayStats& stats);
    void render(sf::RenderWindow& window);
    void reset();

    float getSpeedMultiplier() const;
};
