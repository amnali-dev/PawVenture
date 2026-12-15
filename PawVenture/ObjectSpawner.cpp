#include "ObjectSpawner.h"
#include "GroundBarrier.h"
#include "OverheadObstacle.h"
#include "Coin.h"
#include "FishBonus.h"
#include <algorithm>

ObjectSpawner::ObjectSpawner()
    : spawnTimer(0.f),
    spawnInterval(1.8f),
    elapsedTime(0.f),
    speedMultiplier(1.0f),
    rng(std::random_device{}()) {
}

sf::FloatRect ObjectSpawner::getCatHitbox(const Cat& cat) const {
    sf::FloatRect raw = cat.cat_sprite.getGlobalBounds();
    // Tighten horizontal padding around sprite transparency
    float left = raw.position.x + 22.f;
    float width = raw.size.x - 44.f;
    float top = raw.position.y + 18.f;
    float height = raw.size.y - 24.f;

    // Adjust hitbox dynamically based on CatState (Jumping vs Sliding)
    if (cat.getState() == CatState::Jumping) {
        top -= 95.f;
    }
    else if (cat.getState() == CatState::Sliding) {
        top += height * 0.48f;
        height *= 0.52f;
    }

    return sf::FloatRect({ left, top }, { width, height });
}

void ObjectSpawner::spawnNextWave() {
    std::uniform_int_distribution<int> patternDist(0, 3);
    int pattern = patternDist(rng);

    const float spawnX = static_cast<float>(WIN_WIDTH) + 40.f;
    const float groundTopY = 515.f; // Matches cat's feet level in Cat.cpp

    if (pattern == 0) {
        // Ground barrier with arc of coins above it
        objects.push_back(std::make_unique<GroundBarrier>(spawnX, groundTopY));
        objects.push_back(std::make_unique<Coin>(spawnX - 35.f, groundTopY - 125.f));
        objects.push_back(std::make_unique<Coin>(spawnX + 10.f, groundTopY - 145.f));
        objects.push_back(std::make_unique<Coin>(spawnX + 55.f, groundTopY - 125.f));
    }
    else if (pattern == 1) {
        // Overhead barrier (slide under) with low coins
        objects.push_back(std::make_unique<OverheadObstacle>(spawnX, groundTopY));
        objects.push_back(std::make_unique<Coin>(spawnX + 15.f, groundTopY - 38.f));
    }
    else if (pattern == 2) {
        // Ground barrier followed by high FishBonus reward
        objects.push_back(std::make_unique<GroundBarrier>(spawnX, groundTopY));
        objects.push_back(std::make_unique<FishBonus>(spawnX + 140.f, groundTopY - 135.f));
    }
    else {
        // Straight line of coins + rare FishBonus
        for (int i = 0; i < 3; ++i) {
            objects.push_back(std::make_unique<Coin>(spawnX + i * 48.f, groundTopY - 45.f));
        }
        objects.push_back(std::make_unique<FishBonus>(spawnX + 155.f, groundTopY - 95.f));
    }
}

void ObjectSpawner::update(float dt, float baseSpeed, Cat& cat, GameplayStats& stats) {
    elapsedTime += dt;

    // Gradually increase difficulty over time (capped at 2.0x speed)
    speedMultiplier = std::min(2.0f, 1.0f + (elapsedTime * 0.015f));
    spawnInterval = std::max(0.95f, 1.8f - (elapsedTime * 0.01f));

    // Passive distance score
    stats.score += static_cast<int>(dt * 15.f * speedMultiplier);

    // Spawn waves
    spawnTimer += dt;
    if (spawnTimer >= spawnInterval) {
        spawnNextWave();
        spawnTimer = 0.f;
    }

    float currentSpeed = baseSpeed * speedMultiplier;
    sf::FloatRect catBox = getCatHitbox(cat);

    // Polymorphic update & collision loop
    for (auto& obj : objects) {
        if (!obj->isActive()) continue;

        obj->update(dt, currentSpeed);

        if (obj->isActive() && catBox.findIntersection(obj->getBounds()).has_value()) {
            obj->onCollide(cat, stats);
        }
    }

    // Automatic cleanup of off-screen or collected objects
    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [](const std::unique_ptr<GameObject>& obj) {
                return !obj->isActive();
            }),
        objects.end()
    );
}

void ObjectSpawner::render(sf::RenderWindow& window) {
    for (auto& obj : objects) {
        obj->render(window);
    }
}

void ObjectSpawner::reset() {
    objects.clear();
    spawnTimer = 0.f;
    spawnInterval = 1.8f;
    elapsedTime = 0.f;
    speedMultiplier = 1.0f;
}

float ObjectSpawner::getSpeedMultiplier() const {
    return speedMultiplier;
}