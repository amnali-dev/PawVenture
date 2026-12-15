#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
class Obstacles
{
	sf::Texture obstacles_texture;
	int obstacle_speed;
	int random_obstacle;
public:
	Obstacles();
	Obstacles(const Obstacles& ob);
	Obstacles& operator=(const Obstacles& obstacle);
	sf::Sprite obstacles_sprite;
	void moveLeft(sf::Time& dt);
	bool isPlatform();
};

