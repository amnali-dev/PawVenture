#pragma once
#include <SFML/Graphics.hpp>
#include "Globals.h"
#include <iostream>
#include "Cat.h"
class Game
{
public:
	Game(sf::RenderWindow& window);
	sf::RenderWindow& win;
	void startGameLoop();
	Cat cat;
private:
	const int moveGround_speed = 270;
	const int moveScenery_speed = 100;
	void draw();
	void moveGround(sf::Time& dt);
	void moveScenery(sf::Time& dt);
	//textures
	sf::Texture bg_texture, ground_texture, scenery_texture;
	//sprites
	sf::Sprite bg_sprite, ground1_sprite, ground2_sprite, scenery1_sprite,
		scenery2_sprite;

};