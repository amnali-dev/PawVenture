#include "Coin.h"
Coin::Coin() :coin_sprite(coin_texture), coin_anim_speed(0.15f), current_frame(0)
{
	coin_texture.loadFromFile("CatRunner_Assets/Images/Coins/coins_sheet.png");
	coin_sprite.setTextureRect(sf::IntRect({ 0,0 }, { 76,83 }));
	coin_sprite.setScale({ 0.6f,0.6f });
	coin_sprite.setPosition({ 230.f,440.f });
}

void Coin::animation()
{
	if (coin_anim_clock.getElapsedTime().asSeconds() >= coin_anim_speed) {
		current_frame++;
		if (current_frame >= 8) {
			current_frame = 0;
		}
		coin_anim_clock.restart();
	}
	int x = (current_frame % 4) * 76;
	int y = (current_frame / 4) * 83;
	coin_sprite.setTextureRect(sf::IntRect({ x,y }, { 76,83 }));
}
