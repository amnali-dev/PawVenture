#include "Game.h"

Game::Game(sf::RenderWindow& window) :win(window), bg_sprite(bg_texture),
ground1_sprite(ground_texture), ground2_sprite(ground_texture),
scenery1_sprite(scenery_texture), scenery2_sprite(scenery_texture),
obstacles_counter(81), obstacles_spawn(80), run_game(true), is_entered_pressed(false)
{
	//Background
	if (!bg_texture.loadFromFile("CatRunner_Assets/Images/Background/background.png")) {
		std::cout << "Not background image loaded successfully" << std::endl;
	}
	else {
		std::cout << "Background image loaded successfully!" << std::endl;
		bg_sprite.setTexture(bg_texture, true);
	}
	bg_sprite.setScale({ 0.7f,0.725f });
	bg_sprite.setPosition({ 0.f,-100.f });
	//Ground
	if (!ground_texture.loadFromFile("CatRunner_Assets/Images/Ground/ground.png")) {
		std::cout << "Not ground image loaded successfully!" << std::endl;
	}
	else {
		std::cout << "Ground image loaded successfully!" << std::endl;
		ground1_sprite.setTexture(ground_texture, true);
		ground2_sprite.setTexture(ground_texture, true);
	}
	ground1_sprite.setScale({ 0.99999f,2.75f });
	ground1_sprite.setPosition({ -3.9f,470.f });
	ground2_sprite.setScale({ 0.99999f,2.75f });
	ground2_sprite.setPosition({ ground1_sprite.getGlobalBounds().size.x - 10.9f,470.f });
	//scenery
	if (!scenery_texture.loadFromFile("CatRunner_Assets/Images/Scenery/scenery.png")) {
		std::cout << "Scenery image not loaded successfully!" << std::endl;
	}
	else {
		std::cout << "Scenery image loaded successfully!" << std::endl;
		scenery1_sprite.setTexture(scenery_texture, true);
		scenery2_sprite.setTexture(scenery_texture, true);
	}
	scenery1_sprite.setScale({ 0.6f,0.5f });
	scenery1_sprite.setPosition({ -13.f,185.f });
	scenery2_sprite.setScale({ 0.6f,0.5f });
	scenery2_sprite.setPosition({ scenery1_sprite.getGlobalBounds().size.x - 13.1f,185.f });

	//sound
	bg_music.openFromFile("CatRunner_Assets/Audio/music_loop.wav");
	bg_music.setLooping(true);  //for continous repitition
	bg_music.setVolume(10.f);
	//bg_music.play();


}
void Game::startGameLoop()
{
	win.setFramerateLimit(60);
	sf::Clock clock;
	while (win.isOpen()) {   //game loop
		sf::Time dt = clock.restart();
		while (std::optional<sf::Event> event = win.pollEvent()) {   //event loop
			if (event->is<sf::Event::Closed>()) {
				win.close();
			}
			if (event->getIf<sf::Event::KeyPressed>() && run_game) {
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Enter && !is_entered_pressed) {
					is_entered_pressed = true;
					bg_music.play();
				}
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Space && is_entered_pressed) {
					cat.setState(CatState::Jumping);
				}
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Down && is_entered_pressed) {
					cat.setState(CatState::Sliding);
				}
			}
		}

		win.clear();
		doProcessing(dt);
		draw();
		win.display();
	}
}

void Game::doProcessing(sf::Time dt)
{
	if (is_entered_pressed) {
		cat.update();
		sf::FloatRect previous_Cat_Bounds = cat.cat_sprite.getGlobalBounds();
		cat.Jump(dt);
		platformCollision(previous_Cat_Bounds);
		if (obstacles_counter > obstacles_spawn) {
			obstacles.push_back(Obstacles());
			obstacles_counter = 0;
		}
		obstacles_counter++;
		for (int i = 0;i < obstacles.size();) {
			obstacles[i].moveLeft(dt);
			float right_bound = obstacles[i].obstacles_sprite.getGlobalBounds().position.x + obstacles[i].obstacles_sprite.getGlobalBounds().size.x;
			if (right_bound < 0) {
				obstacles.erase(obstacles.begin() + i);
			}
			else {
				i++;
			}
		}
		if (cat.isOnPlatform) {
			bool isPlatformUnderCat = false;
			sf::FloatRect catBounds = cat.cat_sprite.getGlobalBounds();
			for (Obstacles& ob : obstacles) {
				if (!ob.isPlatform())  continue;
				sf::FloatRect platformBounds = ob.obstacles_sprite.getGlobalBounds();
				bool horizontalCheck = catBounds.position.x + catBounds.size.x > platformBounds.position.x
					&& platformBounds.position.x + platformBounds.size.x > catBounds.position.x;
				if (horizontalCheck) {
					isPlatformUnderCat = true;
					break;
				}
			}
			if (!isPlatformUnderCat) {
				cat.fallFromPlatform();
			}
		}
		coin.animation();
		moveGround(dt);
		moveScenery(dt);
	}
}
void Game::draw() {
	win.draw(bg_sprite);
	win.draw(scenery1_sprite);
	win.draw(scenery2_sprite);
	win.draw(ground1_sprite);
	win.draw(ground2_sprite);
	win.draw(cat.cat_sprite);
	for (Obstacles& obs : obstacles) {
		win.draw(obs.obstacles_sprite);
	}
}

void Game::moveGround(sf::Time& dt)
{
	ground1_sprite.move({ -moveGround_speed * dt.asSeconds(),0.f });
	ground2_sprite.move({ -moveGround_speed * dt.asSeconds(),0.f });
	if (ground1_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x < 0) {
		ground1_sprite.setPosition({ (ground2_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x) - 10.9f,470.f });
	}
	if (ground2_sprite.getGlobalBounds().position.x + ground2_sprite.getGlobalBounds().size.x < 0) {
		ground2_sprite.setPosition({ (ground1_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x) - 10.9f,470.f });
	}
}

void Game::moveScenery(sf::Time& dt)
{
	scenery1_sprite.move({ -moveScenery_speed * dt.asSeconds(),0.f });
	scenery2_sprite.move({ -moveScenery_speed * dt.asSeconds(),0.f });
	if (scenery1_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x < 0) {
		scenery1_sprite.setPosition({ (scenery2_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x) - 13.1f,185.f });
	}
	if (scenery2_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x < 0) {
		scenery2_sprite.setPosition({ (scenery1_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x) - 13.1f,185.f });
	}
}

void Game::platformCollision(const sf::FloatRect prevCatBounds)   //previousCatBounds  
{
	sf::FloatRect currentBounds = cat.cat_sprite.getGlobalBounds();
	float prev_bottom = prevCatBounds.position.y + prevCatBounds.size.y;
	float current_bottom = currentBounds.position.y + currentBounds.size.y;
	for (Obstacles& ob : obstacles) {
		if (!ob.isPlatform()) {
			continue;
		}
		sf::FloatRect platformBounds = ob.obstacles_sprite.getGlobalBounds();
		float platformTop = platformBounds.position.y;
		bool isFalling = (prev_bottom < current_bottom);
		bool crossedTop = prev_bottom <= platformTop && current_bottom >= platformTop;
		bool horizontalCheck = currentBounds.position.x + currentBounds.size.x > platformBounds.position.x
			&& platformBounds.position.x + platformBounds.size.x > currentBounds.position.x;
		if (isFalling && horizontalCheck && crossedTop) {
			cat.landOn(462.f);   //platformTop
			break;
		}
	}
}