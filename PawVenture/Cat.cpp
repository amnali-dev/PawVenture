#include "Cat.h"

Cat::Cat() :cat_sprite(cat_texture), currentFrame(0), anim_speed(0.15f), currentState(CatState::Running)
{
	cat_texture.loadFromFile("CatRunner_Assets/Images/Cat/cat_sheet.png");
	cat_sprite.setTextureRect(sf::IntRect({ 0,0 }, { 170,139 }));

	cat_sprite.setScale({ 0.7f,0.7f });
	cat_sprite.setPosition({ 100.f,425.f });

}

void Cat::setState(CatState state)
{
	if (currentState != state) {
		currentState = state;
		currentFrame = 0;
		anim_Clock.restart();
	}
}

void Cat::update()
{
	if (anim_Clock.getElapsedTime().asSeconds() >= anim_speed) {
		currentFrame++;
		if (currentFrame >= 4) {
			if (currentState == CatState::Running)
				currentFrame = 0;
			else {
				setState(CatState::Running);
			}
		}
		anim_Clock.restart();
	}
	if (currentState == CatState::Running) {
		cat_sprite.setTextureRect(sf::IntRect({ currentFrame * 170,0 }, { 170,139 }));
	}
	else if (currentState == CatState::Jumping) {
		cat_sprite.setTextureRect(sf::IntRect({ currentFrame * 170,139 }, { 170,139 }));
	}
	else if (currentState == CatState::Sliding) {
		cat_sprite.setTextureRect(sf::IntRect({ currentFrame * 170,278 }, { 170,139 }));
	}
}