#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "AudioManager.h"
#include "LeaderboardManager.h"

class ScreenState;

struct GameContext
{
    sf::RenderWindow& window;
    const sf::Font& font;
    AudioManager& audio;
    LeaderboardManager& leaderboard;
    const sf::Texture* bgTexture = nullptr;

    std::unique_ptr<ScreenState> nextState;
    std::unique_ptr<ScreenState> pushState;
    bool popState = false;
};

class ScreenState
{
public:
    explicit ScreenState(GameContext& context) : m_ctx(context) {}
    virtual ~ScreenState() = default;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

    virtual bool isOverlay() const { return false; }

protected:
    GameContext& m_ctx;
};