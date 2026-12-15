#include "Coin.h"

Coin::Coin(float spawnX, float spawnY) : Collectible(0, 1) {
    if (!texture.loadFromFile("CatRunner_Assets/Images/Collectibles/coin.png")) {
        sf::Image fallback({ 34, 34 }, sf::Color::Transparent);
        for (unsigned int x = 0; x < 34; ++x) {
            for (unsigned int y = 0; y < 34; ++y) {
                float dx = static_cast<float>(x) - 16.5f;
                float dy = static_cast<float>(y) - 16.5f;
                float distSq = dx * dx + dy * dy;
                if (distSq <= 15.f * 15.f) {
                    fallback.setPixel({ x, y }, distSq <= 11.f * 11.f
                        ? sf::Color(255, 215, 0)
                        : sf::Color(218, 165, 32));
                }
            }
        }
        (void)texture.loadFromImage(fallback);
    }

    sprite.setTexture(texture, true);
    baseY = spawnY;
    sprite.setPosition({ spawnX, baseY });
}