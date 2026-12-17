#pragma once
#include <SFML/Graphics.hpp>

enum class CatState
{
	Running,
	Jumping,
	Sliding
};

class Cat
{
	sf::Texture cat_texture;
	CatState currentState;
	int currentFrame;  // 0 to 3
	float anim_speed;
	sf::Clock anim_Clock;
	sf::Clock physics_Clock;

	const float groundY = 425.f;
	float velocityY = 0.f;
	const float jumpVelocity = -750.f;
	const float gravity = 2500.f;

public:
	sf::Sprite cat_sprite;
	Cat();
	void setState(CatState state);
	void update();
	CatState getState() const { return currentState; }
};