#include "GroundBarrier.h"

GroundBarrier::GroundBarrier(float spawnX, float groundY) : Obstacle(8.f) {
    if (!texture.loadFromFile("CatRunner_Assets/Images/Obstacles/crate.png")) {
        // Fallback procedural crate texture so the game never crashes if PNG is missing
        sf::Image fallback({ 58, 58 }, sf::Color(184, 115, 51));
        for (unsigned int x = 0; x < 58; ++x) {
            for (unsigned int y = 0; y < 58; ++y) {
                if (x < 4 || x >= 54 || y < 4 || y >= 54 || x == y || x + y == 57) {
                    fallback.setPixel({ x, y }, sf::Color(110, 62, 20));
                }
            }
        }
        (void)texture.loadFromImage(fallback);
    }

    sprite.setTexture(texture, true);
    sf::FloatRect bounds = sprite.getGlobalBounds();
    // Place bottom of barrier flush with the grass top
    sprite.setPosition({ spawnX, groundY - bounds.size.y });
}