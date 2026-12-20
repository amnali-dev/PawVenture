#include "GroundBarrier.h"

GroundBarrier::GroundBarrier(float spawnX, float groundY) : Obstacles(8.f) {
    if (!obstacles_texture.loadFromFile("CatRunner_Assets/Images/Obstacles/wooden_crate.png")) {
        sf::Image fallback({ 58, 58 }, sf::Color(184, 115, 51));
        (void)obstacles_texture.loadFromImage(fallback);
    }

    obstacles_sprite.setTexture(obstacles_texture, true);
    obstacles_sprite.setRotation(sf::degrees(0.f));
    obstacles_sprite.setScale({ 0.5f, 0.5f });

    sf::FloatRect bounds = obstacles_sprite.getGlobalBounds();
    obstacles_sprite.setPosition({ spawnX, groundY - bounds.size.y });
}