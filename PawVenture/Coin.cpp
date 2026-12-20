#include "Coin.h"

Coin::Coin(float spawnX, float spawnY)
    : Collectible(0, 1),
    current_frame(0),
    coin_anim_speed(0.15f),
    hasSpriteSheet(false) {

    hasSpriteSheet = texture.loadFromFile("CatRunner_Assets/Images/Coins/coins_sheet.png");

    if (!hasSpriteSheet) {
        // Fallback single yellow coin if coins_sheet.png isn't found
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

    texture.setSmooth(true);
    sprite.setTexture(texture, true);

    if (hasSpriteSheet) {
        sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 76, 83 }));
        sprite.setScale({ 0.6f, 0.6f });
    }

    baseY = spawnY;
    sprite.setPosition({ spawnX, baseY });
}

void Coin::animation() {
    if (!hasSpriteSheet) return;

    if (coin_anim_clock.getElapsedTime().asSeconds() >= coin_anim_speed) {
        current_frame++;
        if (current_frame >= 8) {
            current_frame = 0;
        }
        coin_anim_clock.restart();
    }

    int x = (current_frame % 4) * 76;
    int y = (current_frame / 4) * 83;
    sprite.setTextureRect(sf::IntRect({ x, y }, { 76, 83 }));
}

void Coin::update(float dt, float currentSpeed) {
    animation();
    Collectible::update(dt, currentSpeed);
}
