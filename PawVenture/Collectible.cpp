#include "Collectible.h"
#include <cmath>

Collectible::Collectible(int points, int coins)
    : GameObject(), pointValue(points), coinValue(coins), baseY(0.f), bobTimer(0.f) {
}

void Collectible::update(float dt, float currentSpeed) {
    bobTimer += dt * 5.f;
    sprite.move({ -currentSpeed * dt, 0.f });

    // Subtle vertical floating animation
    sf::Vector2f pos = sprite.getPosition();
    sprite.setPosition({ pos.x, baseY + std::sin(bobTimer) * 5.f });

    sf::FloatRect bounds = sprite.getGlobalBounds();
    if (bounds.position.x + bounds.size.x < 0.f) {
        deactivate();
    }
}

void Collectible::render(sf::RenderWindow& window) {
    if (active) {
        window.draw(sprite);
    }
}

sf::FloatRect Collectible::getBounds() const {
    return sprite.getGlobalBounds();
}

void Collectible::onCollide(Cat& cat, GameplayStats& stats) {
    (void)cat;
    stats.score += pointValue;
    stats.coins += coinValue;
    deactivate();
}
