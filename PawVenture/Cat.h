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
	int currentFrame;  // 0 to 3 = total 4 frames
	float anim_speed;
	sf::Clock anim_Clock;
	sf::Clock physics_Clock;

	const float defaultGroundY = 425.f;
	float currentGroundY = 425.f;
	float velocityY = 0.f;
	const float jumpVelocity = -680.f; // previous -720.f
	const float gravity = 1700.f;      


public:
	sf::Sprite cat_sprite;
	Cat();    //default ctor
	void setState(CatState state);  //function to set cat states
	void update();
	CatState getState() const { return currentState; }
	float getVelocityY() const { return velocityY; }
	float getDefaultGroundY() const { return defaultGroundY; }
	void setGroundLevel(float y) { currentGroundY = y; }
	void landOnPlatform(float platformTopY);
};
