#include "Game.h"

Game::Game(sf::RenderWindow& window) :win(window), bg_sprite(bg_texture),
ground1_sprite(ground_texture), ground2_sprite(ground_texture),
scenery1_sprite(scenery_texture), scenery2_sprite(scenery_texture)
{
	// Background
	if (!bg_texture.loadFromFile("CatRunner_Assets/Images/Background/background.png")) {
		std::cout << "Not background image loaded successfully" << std::endl;
	}
	else {
		std::cout << "Background image loaded successfully!" << std::endl;
		bg_sprite.setTexture(bg_texture, true);
	}
	bg_sprite.setScale({ 0.7f,0.725f });
	bg_sprite.setPosition({ 0.f,-100.f });

	// Ground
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

	// Scenery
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

	// Cartoonish Game HUD Setup
	hudFontLoaded = hudFont.openFromFile("C:/Windows/Fonts/comicbd.ttf");
	if (!hudFontLoaded) {
		hudFontLoaded = hudFont.openFromFile("C:/Windows/Fonts/arial.ttf");
	}

	// Warm cream HUD panels with thick dark-brown cartoon outlines
	scoreBox.setSize({ 205.f, 48.f });
	scoreBox.setPosition({ 24.f, 18.f });
	scoreBox.setFillColor(sf::Color(255, 245, 214, 230));
	scoreBox.setOutlineColor(sf::Color(110, 62, 24));
	scoreBox.setOutlineThickness(4.f);

	coinsBox.setSize({ 165.f, 48.f });
	coinsBox.setPosition({ 246.f, 18.f });
	coinsBox.setFillColor(sf::Color(255, 245, 214, 230));
	coinsBox.setOutlineColor(sf::Color(110, 62, 24));
	coinsBox.setOutlineThickness(4.f);

	fishBox.setSize({ 170.f, 48.f });
	fishBox.setPosition({ 428.f, 18.f });
	fishBox.setFillColor(sf::Color(255, 245, 214, 230));
	fishBox.setOutlineColor(sf::Color(110, 62, 24));
	fishBox.setOutlineThickness(4.f);

	// Cartoon gold coin emblem inside the Coins panel
	coinIcon.setRadius(14.f);
	coinIcon.setPosition({ 260.f, 28.f });
	coinIcon.setFillColor(sf::Color(255, 210, 35));
	coinIcon.setOutlineColor(sf::Color(145, 90, 15));
	coinIcon.setOutlineThickness(3.f);

	coinInner.setRadius(8.f);
	coinInner.setPosition({ 266.f, 34.f });
	coinInner.setFillColor(sf::Color(255, 238, 110));

	// Cartoon blue fish emblem inside the Fish panel
	fishBody.setRadius(12.f);
	fishBody.setScale({ 1.25f, 0.8f });
	fishBody.setPosition({ 448.f, 32.f });
	fishBody.setFillColor(sf::Color(65, 185, 255));
	fishBody.setOutlineColor(sf::Color(25, 85, 140));
	fishBody.setOutlineThickness(2.5f);

	fishTail.setPointCount(3);
	fishTail.setPoint(0, { 450.f, 42.f });
	fishTail.setPoint(1, { 439.f, 33.f });
	fishTail.setPoint(2, { 439.f, 51.f });
	fishTail.setFillColor(sf::Color(65, 185, 255));
	fishTail.setOutlineColor(sf::Color(25, 85, 140));
	fishTail.setOutlineThickness(2.5f);

	if (hudFontLoaded) {
		scoreText.setFont(hudFont);
		scoreText.setCharacterSize(24);
		scoreText.setFillColor(sf::Color(255, 130, 35));
		scoreText.setOutlineColor(sf::Color(85, 42, 14));
		scoreText.setOutlineThickness(2.5f);
		scoreText.setPosition({ 40.f, 26.f });

		coinsText.setFont(hudFont);
		coinsText.setCharacterSize(24);
		coinsText.setFillColor(sf::Color(255, 200, 20));
		coinsText.setOutlineColor(sf::Color(85, 42, 14));
		coinsText.setOutlineThickness(2.5f);
		coinsText.setPosition({ 300.f, 26.f });

		fishText.setFont(hudFont);
		fishText.setCharacterSize(24);
		fishText.setFillColor(sf::Color(65, 185, 255));
		fishText.setOutlineColor(sf::Color(25, 70, 115));
		fishText.setOutlineThickness(2.5f);
		fishText.setPosition({ 488.f, 26.f });
	}
}

void Game::startGameLoop()
{
	sf::Clock clock;
	while (win.isOpen()) {   // game loop
		sf::Time dt = clock.restart();
		while (std::optional<sf::Event> event = win.pollEvent()) {   // event loop
			if (event->is<sf::Event::Closed>()) {
				win.close();
			}
			if (event->getIf<sf::Event::KeyPressed>()) {
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Space) {
					cat.setState(CatState::Jumping);
				}
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Down) {
					cat.setState(CatState::Sliding);
				}
			}
		}

		win.clear();
		cat.update();
		spawner.update(dt.asSeconds(), static_cast<float>(moveGround_speed), cat, stats);

		// Increase Score over time (+1 point every 0.1s = 10 pts/sec) while running
		if (!stats.isGameOver) {
			scoreTimer += dt.asSeconds();
			while (scoreTimer >= 0.1f) {
				stats.score += 1;
				scoreTimer -= 0.1f;
			}
		}

		if (hudFontLoaded) {
			scoreText.setString("SCORE: " + std::to_string(stats.score));
			coinsText.setString("x " + std::to_string(stats.coins));
			fishText.setString("x " + std::to_string(stats.fish));
		}

		moveGround(dt);
		moveScenery(dt);
		draw();
		win.display();
	}
}

void Game::draw() {
	win.draw(bg_sprite);
	win.draw(scenery1_sprite);
	win.draw(scenery2_sprite);
	win.draw(ground1_sprite);
	win.draw(ground2_sprite);
	spawner.render(win);
	win.draw(cat.cat_sprite);

	// Draw cartoon HUD badges on top
	win.draw(scoreBox);
	win.draw(coinsBox);
	win.draw(fishBox);
	win.draw(coinIcon);
	win.draw(coinInner);
	win.draw(fishTail);
	win.draw(fishBody);
	if (hudFontLoaded) {
		win.draw(scoreText);
		win.draw(coinsText);
		win.draw(fishText);
	}
}

void Game::moveGround(sf::Time& dt)
{
	ground1_sprite.move({ -moveGround_speed * dt.asSeconds(), 0.f });
	ground2_sprite.move({ -moveGround_speed * dt.asSeconds(), 0.f });

	if (ground1_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x < 0) {
		ground1_sprite.setPosition({ ground2_sprite.getGlobalBounds().position.x + ground2_sprite.getGlobalBounds().size.x - 7.f, 470.f });
	}
	if (ground2_sprite.getGlobalBounds().position.x + ground2_sprite.getGlobalBounds().size.x < 0) {
		ground2_sprite.setPosition({ ground1_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x - 7.f, 470.f });
	}
}

void Game::moveScenery(sf::Time& dt)
{
	scenery1_sprite.move({ -moveScenery_speed * dt.asSeconds(), 0.f });
	scenery2_sprite.move({ -moveScenery_speed * dt.asSeconds(), 0.f });

	if (scenery1_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x < 0) {
		scenery1_sprite.setPosition({ scenery2_sprite.getGlobalBounds().position.x + scenery2_sprite.getGlobalBounds().size.x - 0.1f, 185.f });
	}
	if (scenery2_sprite.getGlobalBounds().position.x + scenery2_sprite.getGlobalBounds().size.x < 0) {
		scenery2_sprite.setPosition({ scenery1_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x - 0.1f, 185.f });
	}
}