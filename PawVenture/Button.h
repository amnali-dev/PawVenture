#pragma once
#include <SFML/Graphics.hpp>
#include <string>

enum class ButtonStyle
{
	WoodLeafPill,   // Main Menu cream/amber pills with sprouting green leaves
	RoundCream,     // Main Menu top-right circular cream sound button
	JellyPill,      // Glossy candy capsule (Home, Restart, Level Select, Settings, etc.)
	JellySquircle   // Glossy plump squircle (Pause, Jump, Slide)
};

enum class ButtonTheme
{
	Cream,
	AmberPlay,
	Pink,
	Green,
	Gold,
	Sky,
	Purple,
	CreamInactive,
	// Compatibility aliases
	Emerald = Green,
	Amber = Gold,
	Crimson = Pink,
	Slate = Sky
};

enum class ButtonIcon
{
	None, Play, Trophy, Gear, Exit, Home, Restart,
	Pause, Back, Music, Sound, SoundOff, Plus, Minus,
	Leaf, Star, Flame, ArrowUp, ArrowDown
};

// Shared warm cream/chocolate theme helpers
sf::Color lerpColor(sf::Color a, sf::Color b, float t);
sf::Color shiftHue(sf::Color c, float degDelta, float satScale = 1.f, float valScale = 1.f);
sf::ConvexShape makeRoundedShape(sf::Vector2f size, float radius, int seg = 10);
sf::VertexArray makeRoundedGradient(sf::Vector2f pos, sf::Vector2f size, float radius,
	sf::Color topCol, sf::Color botCol, int seg = 10);
void drawPawPrint(sf::RenderWindow& win, sf::Vector2f center, float size, float angleDeg, sf::Color color);
void drawCreamPanel(sf::RenderWindow& win, sf::Vector2f center, sf::Vector2f size,
	float radius = 26.f, float outlineW = 3.2f, bool shadow = true, bool sidePaws = false);
void drawPawBannerBar(sf::RenderWindow& win, sf::Vector2f barCenter, sf::Vector2f barSize, float pawRadius = 46.f);
void drawCoinProgressBar(sf::RenderWindow& win, sf::Vector2f barCenter, sf::Vector2f barSize,
	float coinRadius, float progress, float flashT = 0.f);

void drawSproutLeaves(sf::RenderWindow& win, sf::Vector2f edgePos, float dir, float scale = 1.f,
	sf::Color outlineCol = sf::Color(86, 46, 20));
void drawWoodenSignPlank(sf::RenderWindow& win, sf::Vector2f center, sf::Vector2f size);
void drawPeekingCat(sf::RenderWindow& win, sf::Vector2f plankTopCenter, float timeSec, float scale = 1.f);

class Button
{
public:
	Button(const sf::Font& font,
		const std::string& label,
		sf::Vector2f position,
		sf::Vector2f size = { 260.f, 46.f },
		unsigned int charSize = 20);

	void setText(const std::string& label);
	void setSubtext(const std::string& sub);
	void setStyle(ButtonStyle style);
	void setTheme(ButtonTheme theme);
	void setIcon(ButtonIcon icon);
	void setActive(bool active);
	void setShowLeaves(bool show) { m_showLeaves = show; }
	void setShowShimmer(bool show) { m_showShimmer = show; }

	void update(float dt, bool mouseDown);
	bool updateHover(sf::Vector2f mousePos);
	bool isClicked(sf::Vector2f mousePos) const;
	void draw(sf::RenderWindow& window) const;

private:
	sf::FloatRect getHitRect() const;
	void drawIcon(sf::RenderWindow& win, sf::Vector2f center, float size,
		sf::Color fillCol, sf::Color outlineCol, float outlineThick, bool useOutline) const;

	sf::Text m_text;
	sf::Text m_subtext;
	sf::Vector2f m_basePosition;
	sf::Vector2f m_size;
	ButtonStyle m_style = ButtonStyle::JellyPill;
	ButtonTheme m_theme = ButtonTheme::Green;
	ButtonIcon m_icon = ButtonIcon::None;

	sf::Color m_outlineCol{ 28, 92, 14 };
	sf::Color m_lipCol{ 52, 152, 22 };
	sf::Color m_topCol{ 118, 228, 52 };
	sf::Color m_botCol{ 64, 186, 26 };
	sf::Color m_textCol{ 255, 255, 255 };
	sf::Color m_textOutlineCol{ 28, 92, 14 };
	bool m_textOutlined = true;
	bool m_iconOutlined = true;
	bool m_showLeaves = false;
	bool m_showShimmer = false;

	bool m_isHovered = false;
	bool m_isActive = false;
	float m_hoverT = 0.f;
	float m_pressT = 0.f;
	float m_animTime = 0.f;
	float m_phaseOffset = 0.f;
};
