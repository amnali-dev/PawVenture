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

    // Proportional padding (avoids negative width/height regardless of sprite scale)
    float padX = raw.size.x * 0.15f;
    float padY = raw.size.y * 0.10f;

    float left = raw.position.x + padX;
    float width = std::max(10.f, raw.size.x - padX * 2.f);
    float top = raw.position.y + padY;
    float height = std::max(10.f, raw.size.y - padY * 2.f);

    // Only shrink the hitbox slightly if sliding doesn't already change the sprite height
    if (cat.getState() == CatState::Sliding) {
        top += height * 0.35f;
        height *= 0.65f;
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
        // Grass platform with coin on top of it
        objects.push_back(std::make_unique<OverheadObstacle>(spawnX, groundTopY));
        objects.push_back(std::make_unique<Coin>(spawnX + 80.f, groundTopY - 115.f));
    }

    else if (pattern == 2) {
        // Ground barrier followed by high FishBonus reward
        objects.push_back(std::make_unique<GroundBarrier>(spawnX, groundTopY));
        objects.push_back(std::make_unique<FishBonus>(spawnX + 140.f, groundTopY - 115.f));

    }
    else {
        // Straight line of coins + rare FishBonus
        for (int i = 0; i < 3; ++i) {
            objects.push_back(std::make_unique<Coin>(spawnX + i * 62.f, groundTopY - 58.f));
        }
        objects.push_back(std::make_unique<FishBonus>(spawnX + 205.f, groundTopY - 78.f));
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

    // Reset ground each frame; if still on a platform, onCollide() raises it again
    cat.setGroundLevel(cat.getDefaultGroundY());

    // Polymorphic update & collision loop
    for (auto& obj : objects) {
        if (!obj->isActive()) continue;

        obj->update(dt, currentSpeed);

        if (obj->isActive() && catBox.findIntersection(obj->getBounds()).has_value()) {
            obj->onCollide(cat, stats);
        }
    }

    // Automatic cleanup of off-screen or collected objects
    //Clean-up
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