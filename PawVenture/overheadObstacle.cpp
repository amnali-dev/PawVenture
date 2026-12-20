#include "OverheadObstacle.h"

OverheadObstacle::OverheadObstacle(float spawnX, float groundY) {
    if (texture.loadFromFile("CatRunner_Assets/Images/Obstacles/obstacles_sheet.png")) {
        int halfW = static_cast<int>(texture.getSize().x) / 2;
        int halfH = static_cast<int>(texture.getSize().y) / 2;

        sprite.setTexture(texture, true);
        // Bottom-left box: grass/brick platform
        sprite.setTextureRect(sf::IntRect({ 0, halfH }, { halfW, halfH }));
    }

    // Wider on X so the cat can run across it, shorter on Y to jump onto
    sprite.setScale({ 0.85f, 0.35f });
    float h = sprite.getGlobalBounds().size.y;
    sprite.setPosition({ spawnX, groundY - h });
}

sf::FloatRect OverheadObstacle::getBounds() const {
    sf::FloatRect b = sprite.getGlobalBounds();
    return sf::FloatRect(
        { b.position.x + b.size.x * 0.03f, b.position.y + b.size.y * 0.12f },
        { b.size.x * 0.94f, b.size.y * 0.80f }
    );
}

void OverheadObstacle::onCollide(Cat& cat, GameplayStats& stats) {
    // Platform landing logic will be wired up in the next steps
}