#include "Cat.h"

Cat::Cat() : cat_sprite(cat_texture), currentFrame(0), anim_speed(0.15f), currentState(CatState::Running)
{
	cat_texture.loadFromFile("CatRunner_Assets/Images/Cat/cat_sheet.png");
	cat_sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 170, 139 }));

	cat_sprite.setScale({ 0.7f, 0.7f });
	cat_sprite.setPosition({ 100.f, groundY });
}

void Cat::setState(CatState state)
{
	// Prevent restarting a jump mid-air
	if (currentState == CatState::Jumping && state == CatState::Jumping)
		return;

	if (currentState != state) {
		currentState = state;
		currentFrame = 0;
		anim_Clock.restart();

		if (state == CatState::Jumping) {
			velocityY = jumpVelocity;
			cat_sprite.setScale({ 0.7f, 0.7f });
		}
		else if (state == CatState::Sliding) {
			velocityY = 0.f;
			// Lower height and keep paws planted at the same ground level
			cat_sprite.setScale({ 0.7f, 0.48f });
			cat_sprite.setPosition({ 100.f, groundY + 30.5f });
		}
		else {
			velocityY = 0.f;
			cat_sprite.setScale({ 0.7f, 0.7f });
			cat_sprite.setPosition({ 100.f, groundY });
		}
	}
}

void Cat::update()
{
	float dt = physics_Clock.restart().asSeconds();

	// Vertical jump arc
	if (currentState == CatState::Jumping) {
		velocityY += gravity * dt;
		cat_sprite.move({ 0.f, velocityY * dt });

		if (cat_sprite.getPosition().y >= groundY) {
			cat_sprite.setPosition({ 100.f, groundY });
			velocityY = 0.f;
			setState(CatState::Running);
		}
	}

	// Sprite sheet frame animation
	if (anim_Clock.getElapsedTime().asSeconds() >= anim_speed) {
		currentFrame++;
		if (currentFrame >= 4) {
			if (currentState == CatState::Running) {
				currentFrame = 0;
			}
			else if (currentState == CatState::Jumping) {
				currentFrame = 3; // Hold airborne pose until landing
			}
			else {
				setState(CatState::Running);
			}
		}
		anim_Clock.restart();
	}

	if (currentState == CatState::Running) {
		cat_sprite.setTextureRect(sf::IntRect({ currentFrame * 170, 0 }, { 170, 139 }));
	}
	else if (currentState == CatState::Jumping) {
		cat_sprite.setTextureRect(sf::IntRect({ currentFrame * 170, 139 }, { 170, 139 }));
	}
	else if (currentState == CatState::Sliding) {
		cat_sprite.setTextureRect(sf::IntRect({ currentFrame * 170, 278 }, { 170, 139 }));
	}
}