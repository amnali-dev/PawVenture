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
	int currentFrame;  //0 to 3 
	float anim_speed;
	sf::Clock anim_Clock;
public:
	sf::Sprite cat_sprite;
	Cat();
	void setState(CatState state);  //state of cat run,jump,slide
	void update();
	CatState getState() const { return currentState; }

};
