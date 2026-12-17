#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <vector>
#include <string>
#include "Globals.h"
#include "Cat.h"
#include "ObjectSpawner.h"
#include "AudioManager.h"
#include "Button.h"
#include "LeaderboardManager.h"

enum class AppState { MainMenu, LevelSelect, Settings, Leaderboard, Playing, Paused, GameOver };

class Game
{
public:
	Game(sf::RenderWindow& window);
	sf::RenderWindow& win;
	void startGameLoop();
	std::optional<Cat> cat;

private:
	// Game State & Speed
	AppState currentState = AppState::MainMenu;
	Difficulty currentDifficulty = Difficulty::Easy;
	int moveGround_speed = 270;
	int moveScenery_speed = 100;

	// Core Loop & Helpers
	void startNewRun(Difficulty difficulty);
	void handleEvent(const sf::Event& event);
	void update(sf::Time& dt);
	void draw();
	void moveGround(sf::Time& dt, float speed);
	void moveScenery(sf::Time& dt, float speed);

	// Subsystems
	AudioManager audio;
	LeaderboardManager leaderboard;
	std::optional<ObjectSpawner> spawner;
	GameplayStats stats;
	float scoreTimer = 0.f;
	int prevCoins = 0, prevFish = 0;
	int lastCoinMilestone = 0;
	float coinBarFlash = 0.f;

	// Friendly Rounded Fonts (declare BEFORE sf::Text members)
	sf::Font hudFont;
	sf::Font titleFont;
	bool hudFontLoaded = false;
	bool titleFontLoaded = false;

	// In-Game HUD
	sf::Text scoreText{ hudFont }, coinsText{ hudFont }, coinProgressText{ hudFont }, fishText{ hudFont };
	sf::Text modeHudText{ hudFont }, controlsHintText{ hudFont };
	sf::CircleShape fishBody;
	sf::ConvexShape fishTail;

	// World Textures & Sprites
	sf::Texture bg_texture, ground_texture, scenery_texture;
	sf::Sprite bg_sprite, ground1_sprite, ground2_sprite, scenery1_sprite, scenery2_sprite;

	// Bright Living Meadow Atmosphere
	struct Cloud { float x, y, scale, speed; };
	struct Bird { float x, y, speed, phase, scale; };
	struct MeadowBloom { float x, y, scale, phase; int kind; sf::Color col; };
	struct Butterfly { float x, y, baseY, vx, phase, scale; sf::Color wingCol; };
	struct Sparkle { float x, y, vx, vy, r, life, maxLife; sf::Color color; };
	struct Dust { float x, y, r, life, maxLife; };

	float menuTime = 0.f;
	float dustTimer = 0.f;
	float catRunX = -120.f;
	float manualHopTimer = -1.f;

	std::vector<Cloud> clouds;
	std::vector<Bird> birds;
	std::vector<MeadowBloom> meadowBlooms;
	std::vector<Butterfly> butterflies;
	std::vector<Sparkle> sparkles;
	std::vector<Dust> dustPuffs;

	void initLiveMenu();
	void updateLiveMenu(float dt);
	void drawLiveMenuWorld();
	void drawCornerMeadowBushes();
	void drawPawVentureSign(sf::Vector2f center);
	void spawnSparkleBurst(sf::Vector2f pos, sf::Color col, int count = 12);
	void updateAllButtons(float dt);

	// Shared Overlay & Title UI
	sf::RectangleShape overlayBackdrop;
	sf::Text panelHeaderText{ titleFont }, bestBadgeText{ hudFont }, menuHintText{ hudFont };

	// Buttons (Menu, Subscreens, Active Gameplay Touch Controls)
	std::optional<Button> btnPlay, btnLeaderboard, btnSettings, btnExit, btnMenuMute;
	std::optional<Button> btnEasy, btnMedium, btnHard, btnLevelBack;
	std::optional<Button> btnMuteMusic, btnMuteSfx, btnVolDown, btnVolUp, btnSettingsBack;
	std::optional<Button> btnTabEasy, btnTabMedium, btnTabHard, btnLeaderboardBack;
	std::optional<Button> btnPauseHud, btnJumpHud, btnSlideHud;
	std::optional<Button> btnResume, btnRestart, btnPauseMute, btnPauseMainMenu;
	std::optional<Button> btnPlayAgain, btnGameOverLeaderboard, btnGameOverMenu;

	// Settings, Leaderboard & Game Over UI
	Difficulty leaderboardTab = Difficulty::Easy;
	sf::Text volumeLabelText{ hudFont }, lbColumnHeader{ hudFont }, pauseInfoText{ hudFont };
	std::vector<sf::Vector2f> lbRowPositions;
	std::vector<sf::Text> lbRankTexts, lbNameTexts, lbScoreTexts;

	bool isNewRecord = false, scoreSaved = false;
	float cursorTimer = 0.f;
	std::string playerNameInput = "Player";
	sf::Text finalScoreText{ hudFont }, newRecordText{ hudFont }, nameHintText{ hudFont }, nameInputText{ hudFont };

	// UI Builders & Refreshers
	void setupMenusAndUi();
	void refreshSettingsUi();
	void refreshLeaderboardUi(Difficulty tab);
	void refreshBestBadge();
	void triggerGameOver();
	void commitHighScoreIfNeeded();
	void updateNameInputDisplay();
};
