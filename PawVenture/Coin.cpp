#include "Coin.h"

Coin::Coin(float spawnX, float spawnY): Collectible(0, 1),current_frame(0),
    coin_anim_speed(0.15f), isSpriteSheetLoaded(false) {

    isSpriteSheetLoaded = texture.loadFromFile("CatRunner_Assets/Images/Coins/coins_sheet.png");


    if (isSpriteSheetLoaded) {
        sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 76, 83 }));
        sprite.setScale({ 0.6f, 0.6f });
    }

    baseY = spawnY;
    sprite.setPosition({ spawnX, baseY });
}

void Coin::animation() {
    if (!isSpriteSheetLoaded) return;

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
