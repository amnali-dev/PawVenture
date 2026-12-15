#include "Cat.h"

Cat::Cat() :cat_sprite(cat_texture), currentFrame(0), anim_speed(0.15f), currentState(CatState::Running),
cat_speed(450), gravity(900), velocity_y(0.f), isGrounded(true), isOnPlatform(false)
{
	cat_texture.loadFromFile("CatRunner_Assets/Images/Cat/cat_sheet.png");
	cat_sprite.setTextureRect(sf::IntRect({ 0,0 }, { 170,139 }));

	cat_sprite.setScale({ 0.7f,0.7f });
	cat_sprite.setPosition({ 100.f,415.f });
	ground_y = cat_sprite.getPosition().y;
}

void Cat::setState(CatState state)
{
	if (!isGrounded && !(state == CatState::Jumping)) {
		return;
	}
	if (currentState != state) {
		currentState = state;
		currentFrame = 0;
		anim_Clock.restart();
	}
	if (state == CatState::Jumping && isGrounded) {
		velocity_y -= cat_speed;
		isGrounded = false;
		isOnPlatform = false;
	}
}

void Cat::update()
{
	if (anim_Clock.getElapsedTime().asSeconds() >= anim_speed) {
		currentFrame++;
		if (currentFrame >= 4) {
			if (currentState == CatState::Running)
				currentFrame = 0;
			else if (currentState == CatState::Jumping) {
				currentFrame = 3;
			}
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

void Cat::Jump(sf::Time& dt)
{

	if (!isGrounded) {   
		velocity_y += gravity * dt.asSeconds();
		cat_sprite.move({ 0.f,velocity_y * dt.asSeconds() });
	}
	if (cat_sprite.getPosition().y >= ground_y && !isOnPlatform && !isGrounded) {
		cat_sprite.setPosition({ cat_sprite.getPosition().x,ground_y });
		velocity_y = 0.f;
		isGrounded = true;
		setState(CatState::Running);
	}
}

void Cat::landOn(float platformTop)
{
	cat_sprite.setPosition({ cat_sprite.getGlobalBounds().position.x,platformTop - cat_sprite.getGlobalBounds().size.y });
	velocity_y = 0.f;
	isGrounded = true;
	setState(CatState::Running);
	isOnPlatform = true;
}

void Cat::fallFromPlatform()
{
	isGrounded = false;
	isOnPlatform = false;
}

