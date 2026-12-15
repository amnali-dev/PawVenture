#pragma once
#include <SFML/Graphics.hpp>
#include<iostream>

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
	int currentFrame;  //0 to 3 
	float anim_speed, velocity_y, ground_y;
	sf::Clock anim_Clock;
public:
	sf::Sprite cat_sprite;
	Cat();
	void setState(CatState state);  //state of cat run,jump,slide
	void update();
	void Jump(sf::Time& dt);
	int cat_speed, gravity;
	void  landOn(float platformTop);
	bool isGrounded;  //to ensure only 1 jump takes place....
	bool isOnPlatform;
	void fallFromPlatform();
};