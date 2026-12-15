#pragma once
#include <SFML/Graphics.hpp>
#include "Globals.h"
#include <iostream>
#include "Cat.h"
#include "ObjectSpawner.h"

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

	// Gameplay systems
	ObjectSpawner spawner;
	GameplayStats stats;
	float scoreTimer = 0.f;

	// Cartoonish Game HUD
	sf::Font hudFont;
	bool hudFontLoaded = false;
	sf::Text scoreText{ hudFont };
	sf::Text coinsText{ hudFont };
	sf::Text fishText{ hudFont };

	sf::RectangleShape scoreBox;
	sf::RectangleShape coinsBox;
	sf::RectangleShape fishBox;

	sf::CircleShape coinIcon;
	sf::CircleShape coinInner;
	sf::CircleShape fishBody;
	sf::ConvexShape fishTail;

	// Textures & sprites
	sf::Texture bg_texture, ground_texture, scenery_texture;
	sf::Sprite bg_sprite, ground1_sprite, ground2_sprite, scenery1_sprite,
		scenery2_sprite;
};