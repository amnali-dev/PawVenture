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

	const float defaultGroundY = 425.f;
	float currentGroundY = 425.f;
	float velocityY = 0.f;
	const float jumpVelocity = -720.f; // was -750.f
	const float gravity = 1700.f;      // was 2500.f then 1850


public:
	sf::Sprite cat_sprite;
	Cat();
	void setState(CatState state);
	void update();
	CatState getState() const { return currentState; }
	float getVelocityY() const { return velocityY; }
	float getDefaultGroundY() const { return defaultGroundY; }
	void setGroundLevel(float y) { currentGroundY = y; }
	void landOnPlatform(float platformTopY);
};
