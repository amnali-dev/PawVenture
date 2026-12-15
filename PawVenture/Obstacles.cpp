#include "Obstacles.h"

Obstacles::Obstacles() :obstacles_sprite(obstacles_texture), obstacle_speed(450)
{
	obstacles_texture.loadFromFile("CatRunner_Assets/Images/Obstacles/obstacles_sheet.png");

	random_obstacle = rand() % 4;
	if (random_obstacle == 0) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 0,0 }, { 356,196 }));
		obstacles_sprite.setScale({ 0.6f,0.6f });
		obstacles_sprite.setPosition({ 1280.f,408.f });
	}
	else if (random_obstacle == 1) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 356,0 }, { 356,196 }));
		obstacles_sprite.setScale({ 0.5f,0.5f });
		obstacles_sprite.setPosition({ 1280.f,431.f });
	}
	else if (random_obstacle == 2) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 0,196 }, { 356,196 }));
		obstacles_sprite.setScale({ 0.9f,0.6f });
		obstacles_sprite.setPosition({ 1280.f,408.f });
	}
	else if (random_obstacle == 3) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 356,196 }, { 356,196 }));
		obstacles_sprite.setRotation(sf::degrees(5.f));
		obstacles_sprite.setScale({ 0.99f,0.99f });
		obstacles_sprite.setPosition({ 1280.f,333.f });
	}
}

void Obstacles::moveLeft(sf::Time& dt)
{
	obstacles_sprite.move({ -obstacle_speed * dt.asSeconds(), 0.f });
}

Obstacles::Obstacles(const Obstacles& ob) :obstacles_texture(ob.obstacles_texture), obstacles_sprite(obstacles_texture)
{
	obstacles_texture = ob.obstacles_texture;
	obstacles_sprite.setTexture(obstacles_texture, true);
	obstacle_speed = ob.obstacle_speed;
	random_obstacle = ob.random_obstacle;
	if (random_obstacle == 0) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 0,0 }, { 356,196 }));
	}
	else if (random_obstacle == 1) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 356,0 }, { 356,196 }));
	}
	else if (random_obstacle == 2) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 0,196 }, { 356,196 }));
	}
	else if (random_obstacle == 3) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 356,196 }, { 356,196 }));
	}
	obstacles_sprite.setScale({ ob.obstacles_sprite.getScale().x,ob.obstacles_sprite.getScale().y });
	obstacles_sprite.setPosition({ ob.obstacles_sprite.getPosition().x,ob.obstacles_sprite.getPosition().y });
	obstacles_sprite.setRotation(ob.obstacles_sprite.getRotation());
}

Obstacles& Obstacles::operator=(const Obstacles& obst)
{
	if (this == &obst) {
		return *this;
	}
	obstacles_texture = obst.obstacles_texture;
	obstacles_sprite.setTexture(obstacles_texture, true);
	random_obstacle = obst.random_obstacle;
	obstacle_speed = obst.obstacle_speed;

	if (random_obstacle == 0) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 0,0 }, { 356,196 }));
	}
	else if (random_obstacle == 1) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 356,0 }, { 356,196 }));
	}
	else if (random_obstacle == 2) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 0,196 }, { 356,196 }));
	}
	else if (random_obstacle == 3) {
		obstacles_sprite.setTextureRect(sf::IntRect({ 356,196 }, { 356,196 }));
	}
	obstacles_sprite.setScale({ obst.obstacles_sprite.getScale().x,obst.obstacles_sprite.getScale().y });
	obstacles_sprite.setPosition({ obst.obstacles_sprite.getPosition().x,obst.obstacles_sprite.getPosition().y });
	obstacles_sprite.setRotation(obst.obstacles_sprite.getRotation());
	return *this;
}

bool Obstacles::isPlatform()
{
	return random_obstacle == 2;
}
