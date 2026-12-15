#include "Obstacle.h"

Obstacle::Obstacle(float padding) : GameObject(), hitboxPadding(padding) {}

void Obstacle::update(float dt, float currentSpeed) {
    sprite.move({ -currentSpeed * dt, 0.f });

    // Deactivate once completely off the left edge of the screen
    sf::FloatRect bounds = sprite.getGlobalBounds();
    if (bounds.position.x + bounds.size.x < 0.f) {
        deactivate();
    }
}

void Obstacle::render(sf::RenderWindow& window) {
    if (active) {
        window.draw(sprite);
    }
}

sf::FloatRect Obstacle::getBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    return sf::FloatRect(
        { bounds.position.x + hitboxPadding, bounds.position.y + hitboxPadding },
        { bounds.size.x - 2.f * hitboxPadding, bounds.size.y - 2.f * hitboxPadding }
    );
}

void Obstacle::onCollide(Cat& cat, GameplayStats& stats) {
    (void)cat;
    stats.isGameOver = true;
    deactivate();
}