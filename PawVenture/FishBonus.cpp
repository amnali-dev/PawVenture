#include "FishBonus.h"

FishBonus::FishBonus(float spawnX, float spawnY) : Collectible(0, 0) {
    if (!texture.loadFromFile("CatRunner_Assets/Images/Collectibles/fish.png")) {
        sf::Image fallback({ 44, 26 }, sf::Color::Transparent);
        for (unsigned int x = 0; x < 44; ++x) {
            for (unsigned int y = 0; y < 26; ++y) {
                // Simple fish body + tail silhouette
                if ((x >= 10 && x <= 38 && y >= 5 && y <= 20) ||
                    (x < 10 && y >= 3 && y <= 22)) {
                    fallback.setPixel({ x, y }, sf::Color(70, 180, 255));
                }
            }
        }
        (void)texture.loadFromImage(fallback);
    }

    sprite.setTexture(texture, true);
    baseY = spawnY;
    sprite.setPosition({ spawnX, baseY });
}

void FishBonus::onCollide(Cat& cat, GameplayStats& stats) {
    Collectible::onCollide(cat, stats);
    stats.fish += 1;
}