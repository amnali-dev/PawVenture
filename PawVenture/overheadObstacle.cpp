#include "OverheadObstacle.h"

OverheadObstacle::OverheadObstacle(float spawnX, float groundY) : Obstacle(6.f) {
    if (!texture.loadFromFile("CatRunner_Assets/Images/Obstacles/overhead.png")) {
        // Fallback suspended barrier placed at head height (cat must slide under)
        sf::Image fallback({ 75, 42 }, sf::Color(200, 60, 60));
        for (unsigned int x = 0; x < 75; ++x) {
            for (unsigned int y = 0; y < 42; ++y) {
                if (x < 4 || x >= 71 || y < 4 || y >= 38) {
                    fallback.setPixel({ x, y }, sf::Color(120, 25, 25));
                }
            }
        }
        (void)texture.loadFromImage(fallback);
    }

    sprite.setTexture(texture, true);
    sf::FloatRect bounds = sprite.getGlobalBounds();
    // Leave 52px clearance above the ground so sliding passes underneath
    sprite.setPosition({ spawnX, groundY - bounds.size.y - 52.f });
}