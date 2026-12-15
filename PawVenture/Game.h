#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Globals.h"
#include <iostream>
#include "Cat.h"
#include "Obstacles.h"
#include "Coin.h"
#include <vector>
class Game
{
	const int moveGround_speed = 270;
	const int moveScenery_speed = 100;
	bool run_game, is_entered_pressed;
	void draw();
	void moveGround(sf::Time& dt);
	void moveScenery(sf::Time& dt);
	//textures
	sf::Texture bg_texture, ground_texture, scenery_texture;
	//sprites
	sf::Sprite bg_sprite, ground1_sprite, ground2_sprite, scenery1_sprite,
		scenery2_sprite;
	sf::Music bg_music;
	void platformCollision(const sf::FloatRect prevCatBounds);
	void doProcessing(sf::Time dt);
public:
	Game(sf::RenderWindow& window);
	sf::RenderWindow& win;
	void startGameLoop();
	Cat cat;
	std::vector<Obstacles> obstacles;
	int obstacles_counter, obstacles_spawn;
	Coin coin;
};