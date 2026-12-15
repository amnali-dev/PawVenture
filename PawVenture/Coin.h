#pragma once
#include <SFML/Graphics.hpp>
class Coin
{
	sf::Texture coin_texture;
	int current_frame;    //0 to 7 frame total 8 frames....
	float coin_anim_speed;
	sf::Clock coin_anim_clock;
public:
	Coin();
	sf::Sprite coin_sprite;
	void animation();
};

