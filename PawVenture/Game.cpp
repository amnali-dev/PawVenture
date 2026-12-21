#include "Game.h"
#include <cmath>
#include <algorithm>
#include <cstdint>

namespace
{
	constexpr float kPi = 3.14159265358979323846f;

	// Warm cream / chocolate / golden theme matching Main Menu & Game Over cards
	const sf::Color kCocoa(104, 46, 18);
	const sf::Color kCocoaDark(74, 30, 12);
	const sf::Color kRusset(138, 78, 44);
	const sf::Color kGoldTitle(255, 206, 62);
	const sf::Color kCreamText(255, 248, 232);
	const sf::Color kGreenAccent(68, 174, 30);

	void centerOrigin(sf::Text& text)
	{
		const sf::FloatRect b = text.getLocalBounds();
		text.setOrigin({ b.position.x + b.size.x * 0.5f, b.position.y + b.size.y * 0.5f });
	}

	void placeText(sf::Text& text, const std::string& str, sf::Vector2f pos)
	{
		text.setString(str);
		centerOrigin(text);
		text.setPosition(pos);
	}

	void styleHudText(sf::Text& text, sf::Color fill, sf::Vector2f pos)
	{
	
		text.setCharacterSize(19);
		text.setStyle(sf::Text::Bold);
		text.setFillColor(fill);
		text.setPosition(pos);
	}

	void drawMiniCoinIcon(sf::RenderWindow& win, sf::Vector2f center, float r)
	{
		sf::CircleShape rim(r + 2.2f, 20);
		rim.setOrigin({ r + 2.2f, r + 2.2f });
		rim.setPosition(center);
		rim.setFillColor(kCocoa);
		win.draw(rim);

		sf::CircleShape outer(r, 20);
		outer.setOrigin({ r, r });
		outer.setPosition(center);
		outer.setFillColor(sf::Color(224, 130, 10));
		win.draw(outer);

		sf::CircleShape face(r * 0.86f, 20);
		face.setOrigin({ r * 0.86f, r * 0.86f });
		face.setPosition({ center.x - 0.5f, center.y - 0.8f });
		face.setFillColor(sf::Color(255, 214, 48));
		win.draw(face);

		sf::CircleShape inner(r * 0.62f, 18);
		inner.setOrigin({ r * 0.62f, r * 0.62f });
		inner.setPosition(center);
		inner.setFillColor(sf::Color(238, 152, 18));
		win.draw(inner);

		drawPawPrint(win, { center.x, center.y + 0.6f }, r * 0.90f, 0.f, sf::Color(255, 240, 128));

		sf::CircleShape gloss(r * 0.16f, 12);
		gloss.setOrigin({ r * 0.16f, r * 0.16f });
		gloss.setPosition({ center.x - r * 0.40f, center.y - r * 0.42f });
		gloss.setFillColor(sf::Color(255, 255, 242, 225));
		win.draw(gloss);
	}

	void drawSoftCloud(sf::RenderWindow& win, sf::Vector2f pos, float sc, sf::Color tint)
	{
		const struct Puff { float x, y, r; } puffs[5] = {
			{ -42.f,  8.f, 20.f },{ -18.f, -8.f, 27.f },{ 10.f, -15.f, 30.f },
			{ 38.f, -2.f, 22.f },{ 12.f, 10.f, 24.f }
		};
		for (const auto& p : puffs) {
			sf::CircleShape c(p.r * sc, 20);
			c.setOrigin({ p.r * sc, p.r * sc });
			c.setPosition({ pos.x + p.x * sc, pos.y + p.y * sc });
			c.setFillColor(tint);
			win.draw(c);
		}
	}

	void drawVerticalTint(sf::RenderWindow& win, float yTop, float yBot, sf::Color topCol, sf::Color botCol)
	{
		const float W = static_cast<float>(WIN_WIDTH);
		sf::VertexArray q(sf::PrimitiveType::Triangles);
		q.append({ { 0.f, yTop }, topCol }); q.append({ { W, yTop }, topCol }); q.append({ { W, yBot }, botCol });
		q.append({ { 0.f, yTop }, topCol }); q.append({ { W, yBot }, botCol }); q.append({ { 0.f, yBot }, botCol });
		win.draw(q);
	}

	void drawDaisy(sf::RenderWindow& win, sf::Vector2f top, float r, sf::Color petalCol = sf::Color(255, 253, 246),
		sf::Color centerCol = sf::Color(255, 206, 52))
	{
		for (int i = 0; i < 6; ++i) {
			const float ang = i * 60.f * (kPi / 180.f);
			sf::CircleShape p(r * 0.56f, 10);
			p.setOrigin({ r * 0.56f, r * 0.56f });
			p.setScale({ 1.2f, 0.80f });
			p.setRotation(sf::degrees(i * 60.f));
			p.setPosition({ top.x + std::cos(ang) * r * 0.68f, top.y + std::sin(ang) * r * 0.68f });
			p.setFillColor(petalCol);
			win.draw(p);
		}
		sf::CircleShape core(r * 0.46f, 10);
		core.setOrigin({ r * 0.46f, r * 0.46f });
		core.setPosition(top);
		core.setFillColor(centerCol);
		win.draw(core);
	}

	void drawCreamCardHeader(sf::RenderWindow& win, sf::Text& header, const std::string& title,
		sf::Vector2f center, sf::Vector2f size, float headerY, float radius = 32.f,
		unsigned int titleSize = 34u, bool sidePaws = true)
	{
		drawCreamPanel(win, center, size, radius, 3.6f, true, sidePaws);
		header.setCharacterSize(titleSize);
		header.setStyle(sf::Text::Bold);
		header.setFillColor(kCocoa);
		header.setOutlineThickness(0.f);
		placeText(header, title, { center.x, headerY });
		win.draw(header);
	}
}

// ============================================================================
// 1. CONSTRUCTOR: Load Friendly Rounded Fonts, World Layers & Audio
// ============================================================================
Game::Game(sf::RenderWindow& window)
	: win(window), bg_sprite(bg_texture), ground1_sprite(ground_texture),
	ground2_sprite(ground_texture), scenery1_sprite(scenery_texture), scenery2_sprite(scenery_texture)
{
	if (bg_texture.loadFromFile("CatRunner_Assets/Images/Background/background.png"))
		bg_sprite.setTexture(bg_texture, true);
	bg_sprite.setScale({ 0.7f, 0.725f });
	bg_sprite.setPosition({ 0.f, -100.f });

	if (ground_texture.loadFromFile("CatRunner_Assets/Images/Ground/ground.png")) {
		ground1_sprite.setTexture(ground_texture, true);
		ground2_sprite.setTexture(ground_texture, true);
	}
	ground1_sprite.setScale({ 0.99999f, 2.75f });
	ground1_sprite.setPosition({ -3.9f, 470.f });
	ground2_sprite.setScale({ 0.99999f, 2.75f });
	ground2_sprite.setPosition({ ground1_sprite.getGlobalBounds().size.x - 10.9f, 470.f });

	if (scenery_texture.loadFromFile("CatRunner_Assets/Images/Scenery/scenery.png")) {
		scenery1_sprite.setTexture(scenery_texture, true);
		scenery2_sprite.setTexture(scenery_texture, true);
	}
	scenery1_sprite.setScale({ 0.6f, 0.5f });
	scenery1_sprite.setPosition({ -13.f, 185.f });
	scenery2_sprite.setScale({ 0.6f, 0.5f });
	scenery2_sprite.setPosition({ scenery1_sprite.getGlobalBounds().size.x - 13.1f, 185.f });

	// Friendly rounded game fonts (falls back safely to standard Windows fonts)
	hudFontLoaded = hudFont.openFromFile("C:/Windows/Fonts/ARLRDBD.TTF") ||
		hudFont.openFromFile("C:/Windows/Fonts/trebucbd.ttf") ||
		hudFont.openFromFile("C:/Windows/Fonts/segoeuib.ttf") ||
		hudFont.openFromFile("C:/Windows/Fonts/arial.ttf");

	titleFontLoaded = titleFont.openFromFile("C:/Windows/Fonts/COOPBL.TTF") ||
		titleFont.openFromFile("C:/Windows/Fonts/BRLNSDB.TTF") ||
		titleFont.openFromFile("C:/Windows/Fonts/ARLRDBD.TTF") ||
		titleFont.openFromFile("C:/Windows/Fonts/trebucbd.ttf");
	if (!titleFontLoaded) titleFont = hudFont;

	// Gameplay HUD fish icon (inside its own pill right next to the separate Coins pill)
	fishBody.setRadius(10.f);
	fishBody.setScale({ 1.25f, 0.8f });
	fishBody.setPosition({ 398.f, 30.f });
	fishBody.setFillColor(sf::Color(86, 194, 248));
	fishBody.setOutlineColor(sf::Color(28, 86, 142));
	fishBody.setOutlineThickness(2.2f);

	fishTail.setPointCount(3);
	fishTail.setPoint(0, { 400.f, 38.f });
	fishTail.setPoint(1, { 389.f, 30.f });
	fishTail.setPoint(2, { 389.f, 46.f });
	fishTail.setFillColor(sf::Color(86, 194, 248));
	fishTail.setOutlineColor(sf::Color(28, 86, 142));
	fishTail.setOutlineThickness(2.2f);

	if (hudFontLoaded) {
		styleHudText(scoreText, kCocoa, { 38.f, 25.f });
		styleHudText(coinsText, kCocoa, { 279.f, 25.f });
		styleHudText(fishText, kCocoa, { 432.f, 25.f });
		coinProgressText.setCharacterSize(13u);
		coinProgressText.setStyle(sf::Text::Bold);
		coinProgressText.setFillColor(kCocoaDark);
	}

	initLiveMenu();
	cat.emplace();
	setupMenusAndUi();
	audio.setMood(AudioMood::Menu);
	audio.startMusic();
}

// ============================================================================
// 2. BRIGHT LIVING MEADOW, CORNER DAISY BUSHES & PAW VENTURE SIGN
// ============================================================================
void Game::initLiveMenu()
{
	const float W = static_cast<float>(WIN_WIDTH);

	clouds = {
		{ 140.f,  98.f, 1.18f, 15.f },
		{ 420.f,  62.f, 0.65f, 11.f },
		{ 910.f,  94.f, 1.24f, 17.f },
		{ 1180.f, 146.f, 0.78f, 13.f }
	};

	birds = {
		{ 880.f, 128.f, 34.f, 0.0f, 0.90f },
		{ 912.f, 140.f, 32.f, 1.1f, 0.78f },
		{ 260.f, 154.f, 28.f, 0.8f, 0.74f }
	};

	// Small cheerful daisies & blossoms scattered cleanly along the sunny grass lip
	const sf::Color blossomCols[3] = {
		sf::Color(255, 253, 246),
		sf::Color(255, 232, 240),
		sf::Color(255, 244, 198)
	};
	meadowBlooms.clear();
	for (int i = 0; i < 18; ++i) {
		meadowBlooms.push_back({
			static_cast<float>(i) * (W / 15.f) + static_cast<float>((i * 23) % 26),
			472.f + static_cast<float>(i % 3) * 4.f,
			0.75f + static_cast<float>(i % 3) * 0.16f,
			i * 0.77f,
			i % 2,
			blossomCols[i % 3]
			});
	}

	const sf::Color wingCols[3] = {
		sf::Color(255, 224, 96, 232),
		sf::Color(255, 176, 206, 228),
		sf::Color(148, 220, 255, 228)
	};
	butterflies.clear();
	for (int i = 0; i < 4; ++i) {
		const float by = 382.f + static_cast<float>((i * 31) % 62);
		butterflies.push_back({
			static_cast<float>((i * 240 + 80) % static_cast<int>(W)),
			by, by,
			-32.f - (i % 3) * 10.f,
			i * 1.4f,
			0.88f + (i % 2) * 0.16f,
			wingCols[i % 3]
			});
	}
}

void Game::spawnSparkleBurst(sf::Vector2f pos, sf::Color col, int count)
{
	for (int i = 0; i < count; ++i) {
		const float ang = (static_cast<float>(i) / count) * 2.f * kPi + menuTime;
		const float spd = 48.f + static_cast<float>((i * 29) % 85);
		sparkles.push_back({
			pos.x, pos.y,
			std::cos(ang) * spd,
			std::sin(ang) * spd - 20.f,
			3.0f + static_cast<float>(i % 3) * 1.2f,
			0.f,
			0.45f + static_cast<float>(i % 3) * 0.12f,
			col
			});
	}
}

void Game::updateLiveMenu(float dt)
{
	menuTime += dt;
	const float W = static_cast<float>(WIN_WIDTH);

	for (auto& c : clouds) {
		c.x -= c.speed * dt;
		if (c.x < -140.f) c.x = W + 140.f;
	}
	for (auto& b : birds) {
		b.x -= b.speed * dt;
		b.y += std::sin(menuTime * 1.8f + b.phase) * 9.f * dt;
		if (b.x < -60.f) b.x = W + 80.f;
	}
	for (auto& mb : meadowBlooms) {
		mb.x -= 140.f * dt;
		if (mb.x < -30.f) mb.x += W + 60.f;
	}
	for (auto& bf : butterflies) {
		bf.x += bf.vx * dt;
		bf.y = bf.baseY + std::sin(menuTime * 3.2f + bf.phase) * 14.f;
		if (bf.x < -40.f) {
			bf.x = W + 50.f;
			bf.baseY = 378.f + std::fmod(bf.baseY + 37.f, 68.f);
		}
	}

	// Natural forward run: cat dashes visibly on left meadow, passes behind buttons, exits right & loops
	catRunX += 72.f * dt;
	if (catRunX > W + 120.f) catRunX = -150.f;

	float hopY = 0.f;
	if (manualHopTimer >= 0.f) {
		manualHopTimer += dt;
		const float dur = 0.62f;
		if (manualHopTimer >= dur) manualHopTimer = -1.f;
		else hopY = std::sin((manualHopTimer / dur) * kPi) * 86.f;
	}

	if (cat) {
		cat->update();
		cat->cat_sprite.setScale({ 0.7f, 0.7f });
		cat->cat_sprite.setPosition({ catRunX, 425.f - hopY });

		if (hopY < 4.f && catRunX > -30.f && catRunX < W + 30.f) {
			dustTimer += dt;
			if (dustTimer >= 0.14f) {
				dustTimer = 0.f;
				dustPuffs.push_back({ catRunX + 18.f, 514.f, 5.2f, 0.f, 0.50f });
			}
		}
	}

	for (auto it = dustPuffs.begin(); it != dustPuffs.end();) {
		it->life += dt; it->x -= 120.f * dt; it->y -= 14.f * dt; it->r += 13.f * dt;
		if (it->life >= it->maxLife) it = dustPuffs.erase(it); else ++it;
	}
	for (auto it = sparkles.begin(); it != sparkles.end();) {
		it->life += dt; it->x += it->vx * dt; it->y += it->vy * dt; it->vy += 110.f * dt;
		if (it->life >= it->maxLife) it = sparkles.erase(it); else ++it;
	}
}

void Game::drawLiveMenuWorld()
{
	const float H = static_cast<float>(WIN_HEIGHT);

	// 1. Bright sunny cartoon blue sky
	drawVerticalTint(win, 0.f, H, sf::Color(58, 178, 255), sf::Color(192, 238, 255));
	win.draw(bg_sprite);

	// 2. Fluffy white clouds & gentle birds
	for (const auto& c : clouds)
		drawSoftCloud(win, { c.x, c.y }, c.scale, sf::Color(255, 255, 255, 235));

	for (const auto& b : birds) {
		const float flap = std::sin(menuTime * 5.2f + b.phase) * 5.f * b.scale;
		const float span = 11.f * b.scale;
		const sf::Color birdCol(58, 86, 122, 165);
		sf::ConvexShape wingL(3);
		wingL.setPoint(0, { b.x, b.y });
		wingL.setPoint(1, { b.x - span, b.y - 3.f + flap });
		wingL.setPoint(2, { b.x - span * 0.3f, b.y + 2.f * b.scale });
		wingL.setFillColor(birdCol); win.draw(wingL);

		sf::ConvexShape wingR(3);
		wingR.setPoint(0, { b.x, b.y });
		wingR.setPoint(1, { b.x + span, b.y - 3.f + flap });
		wingR.setPoint(2, { b.x + span * 0.3f, b.y + 2.f * b.scale });
		wingR.setFillColor(birdCol); win.draw(wingR);
	}

	// 3. Parallax mountains, cottage & windmill + ground base
	win.draw(scenery1_sprite);
	win.draw(scenery2_sprite);
	win.draw(ground1_sprite);
	win.draw(ground2_sprite);

	// Subtle warm earth tone along bottom cliff face
	drawVerticalTint(win, 518.f, H, sf::Color(198, 118, 66, 0), sf::Color(126, 62, 32, 65));

	// 4. Tiny cheerful white meadow daisies sitting along the grass strip
	for (const auto& mb : meadowBlooms) {
		const float sway = std::sin(menuTime * 2.1f + mb.phase) * 1.5f;
		drawDaisy(win, { mb.x + sway, mb.y }, 5.6f * mb.scale, mb.col);
	}

	// 5. Fluttering pastel butterflies
	for (const auto& bf : butterflies) {
		const float flap = 0.35f + 0.65f * std::fabs(std::sin(menuTime * 9.f + bf.phase));
		const float wr = 5.8f * bf.scale;
		sf::CircleShape wL(wr, 10); wL.setOrigin({ wr, wr });
		wL.setScale({ flap, 1.15f }); wL.setRotation(sf::degrees(-24.f));
		wL.setPosition({ bf.x - 2.8f * flap * bf.scale, bf.y });
		wL.setFillColor(bf.wingCol); win.draw(wL);

		sf::CircleShape wR(wr, 10); wR.setOrigin({ wr, wr });
		wR.setScale({ flap, 1.15f }); wR.setRotation(sf::degrees(24.f));
		wR.setPosition({ bf.x + 2.8f * flap * bf.scale, bf.y });
		wR.setFillColor(bf.wingCol); win.draw(wR);
	}

	// 6. Dust puffs & live cat running smoothly along the meadow BEHIND the center menu
	for (const auto& d : dustPuffs) {
		const float fade = 1.f - (d.life / d.maxLife);
		sf::CircleShape p(d.r, 12);
		p.setOrigin({ d.r, d.r });
		p.setPosition({ d.x, d.y });
		p.setFillColor(sf::Color(255, 250, 232, static_cast<std::uint8_t>(145 * fade)));
		win.draw(p);
	}

	if (cat) {
		const float catX = cat->cat_sprite.getPosition().x + 58.f;
		const float heightAbove = std::max(0.f, 425.f - cat->cat_sprite.getPosition().y);
		const float shScale = std::clamp(1.f - heightAbove / 160.f, 0.48f, 1.f);
		sf::CircleShape sh(36.f * shScale, 18);
		sh.setOrigin({ 36.f * shScale, 36.f * shScale });
		sh.setScale({ 1.f, 0.24f });
		sh.setPosition({ catX, 518.f });
		sh.setFillColor(sf::Color(38, 62, 18, static_cast<std::uint8_t>(98 * shScale)));
		win.draw(sh);
		win.draw(cat->cat_sprite);
	}

	for (const auto& sp : sparkles) {
		const float fade = 1.f - (sp.life / sp.maxLife);
		sf::CircleShape p(sp.r * fade, 10);
		p.setOrigin({ sp.r * fade, sp.r * fade });
		p.setPosition({ sp.x, sp.y });
		p.setFillColor(sf::Color(sp.color.r, sp.color.g, sp.color.b, static_cast<std::uint8_t>(240 * fade)));
		win.draw(p);
	}
}

void Game::drawCornerMeadowBushes()
{
	const float W = static_cast<float>(WIN_WIDTH);
	const float H = static_cast<float>(WIN_HEIGHT);

	auto drawBushCluster = [&](float baseX, float dir) {
		const struct Leaf { float x, y, r; sf::Color col; } leaves[5] = {
			{ dir * 18.f,  -12.f, 34.f, sf::Color(86, 168, 42) },
			{ dir * 56.f,  -26.f, 30.f, sf::Color(112, 194, 52) },
			{ dir * 92.f,  -10.f, 26.f, sf::Color(82, 158, 38) },
			{ dir * 124.f,  -4.f, 18.f, sf::Color(124, 206, 56) },
			{ dir * 32.f,  -46.f, 24.f, sf::Color(134, 214, 62) }
		};
		for (const auto& l : leaves) {
			sf::CircleShape cOut(l.r + 3.f, 16);
			cOut.setOrigin({ l.r + 3.f, l.r + 3.f });
			cOut.setPosition({ baseX + l.x, H + l.y });
			cOut.setFillColor(sf::Color(54, 104, 28));
			win.draw(cOut);
		}
		for (const auto& l : leaves) {
			sf::CircleShape c(l.r, 16);
			c.setOrigin({ l.r, l.r });
			c.setPosition({ baseX + l.x, H + l.y });
			c.setFillColor(l.col);
			win.draw(c);
		}
		drawDaisy(win, { baseX + dir * 48.f, H - 36.f }, 12.f);
		drawDaisy(win, { baseX + dir * 94.f, H - 20.f }, 8.5f);
		};

	drawBushCluster(0.f, 1.f);
	drawBushCluster(W, -1.f);
}

void Game::drawPawVentureSign(sf::Vector2f center)
{
	const float bobY = std::sin(menuTime * 2.0f) * 2.2f;
	const sf::Vector2f sc{ center.x, center.y + bobY };
	const sf::Vector2f signSz{ 416.f, 114.f };

	// Soft floating blue paw prints in the bright sky above-left and above-right
	drawPawPrint(win, { sc.x - 246.f, sc.y - 68.f }, 22.f, -22.f, sf::Color(255, 255, 255, 165));
	drawPawPrint(win, { sc.x + 244.f, sc.y - 72.f }, 22.f, 22.f, sf::Color(255, 255, 255, 165));

	// Cute coral-pink paws with cream rim peeking next to the wooden plank
	drawPawPrint(win, { sc.x - 256.f, sc.y + 18.f }, 23.f, -28.f, sf::Color(255, 248, 240));
	drawPawPrint(win, { sc.x - 256.f, sc.y + 18.f }, 18.f, -28.f, sf::Color(238, 128, 128));
	drawPawPrint(win, { sc.x + 248.f, sc.y - 10.f }, 24.f, 20.f, sf::Color(255, 248, 240));
	drawPawPrint(win, { sc.x + 248.f, sc.y - 10.f }, 19.f, 20.f, sf::Color(244, 152, 162));

	// Wooden plank sign with leaf sprouts + smiling peeking orange cat on top
	drawWoodenSignPlank(win, sc, signSz);
	drawPeekingCat(win, { sc.x, sc.y - signSz.y * 0.5f + 4.f }, menuTime, 0.90f);

	// Chunky golden-orange "PAW" text + chocolate-brown paw print anchored right inside 'A'
	sf::Text pawWord(titleFont, "PAW", 74u);
	pawWord.setStyle(sf::Text::Bold);
	pawWord.setOutlineThickness(5.2f);
	pawWord.setOutlineColor(kCocoaDark);
	const sf::FloatRect pb = pawWord.getLocalBounds();
	pawWord.setOrigin({ pb.position.x + pb.size.x * 0.5f, pb.position.y + pb.size.y * 0.5f });

	pawWord.setFillColor(kCocoaDark);
	pawWord.setPosition({ sc.x, sc.y - 22.f });
	win.draw(pawWord);
	pawWord.setFillColor(kGoldTitle);
	pawWord.setPosition({ sc.x, sc.y - 26.f });
	win.draw(pawWord);

	// SFML 3.1+ safe measurement using getLocalBounds() (avoids deprecated findCharacterPos)
	sf::Text measure(titleFont, "A", 74u);
	measure.setStyle(sf::Text::Bold);
	const float aWidth = measure.getLocalBounds().size.x;
	measure.setString("PA");
	const sf::FloatRect paBounds = measure.getLocalBounds();
	measure.setString("PAW");
	const sf::FloatRect pawBounds = measure.getLocalBounds();

	const float aCenterLocalX = (paBounds.position.x + paBounds.size.x) - aWidth * 0.5f;
	const float wordCenterLocalX = pawBounds.position.x + pawBounds.size.x * 0.5f;
	drawPawPrint(win, { sc.x + (aCenterLocalX - wordCenterLocalX), sc.y - 20.f }, 14.5f, -4.f, kCocoaDark);

	// Chunky warm-cream "VENTURE" text tucked cleanly below "PAW"
	sf::Text ventureWord(titleFont, "VENTURE", 38u);
	ventureWord.setStyle(sf::Text::Bold);
	ventureWord.setOutlineThickness(4.0f);
	ventureWord.setOutlineColor(kCocoaDark);
	const sf::FloatRect vb = ventureWord.getLocalBounds();
	ventureWord.setOrigin({ vb.position.x + vb.size.x * 0.5f, vb.position.y + vb.size.y * 0.5f });
	ventureWord.setFillColor(kCocoaDark);
	ventureWord.setPosition({ sc.x, sc.y + 30.f });
	win.draw(ventureWord);
	ventureWord.setFillColor(kCreamText);
	ventureWord.setPosition({ sc.x, sc.y + 27.f });
	win.draw(ventureWord);
}

void Game::updateAllButtons(float dt)
{
	const bool down = win.hasFocus() && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	auto tick = [&](std::optional<Button>& b) { if (b) b->update(dt, down); };

	if (currentState == AppState::MainMenu) {
		tick(btnPlay); tick(btnLeaderboard); tick(btnSettings); tick(btnExit); tick(btnMenuMute);
	}
	else if (currentState == AppState::LevelSelect) {
		tick(btnEasy); tick(btnMedium); tick(btnHard); tick(btnLevelBack);
	}
	else if (currentState == AppState::Settings) {
		tick(btnMuteMusic); tick(btnMuteSfx); tick(btnVolDown); tick(btnVolUp); tick(btnSettingsBack);
	}
	else if (currentState == AppState::Leaderboard) {
		tick(btnTabEasy); tick(btnTabMedium); tick(btnTabHard); tick(btnLeaderboardBack);
	}
	else if (currentState == AppState::Playing) {
		tick(btnPauseHud); tick(btnJumpHud); tick(btnSlideHud);
	}
	else if (currentState == AppState::Paused) {
		tick(btnResume); tick(btnRestart); tick(btnPauseMute); tick(btnPauseMainMenu);
	}
	else if (currentState == AppState::GameOver) {
		tick(btnPlayAgain); tick(btnGameOverLeaderboard); tick(btnGameOverMenu);
	}
}

// ============================================================================
// 3. SETUP MENUS & UNIFIED CREAM/CHOCOLATE/JELLY UI
// ============================================================================
void Game::setupMenusAndUi()
{
	const float cx = WIN_WIDTH * 0.5f;
	const float W = static_cast<float>(WIN_WIDTH);
	const float H = static_cast<float>(WIN_HEIGHT);

	overlayBackdrop.setSize({ W, H });
	overlayBackdrop.setFillColor(sf::Color(48, 28, 12, 96));

	panelHeaderText.setCharacterSize(34u);
	panelHeaderText.setStyle(sf::Text::Bold);

	bestBadgeText.setCharacterSize(15u);
	bestBadgeText.setStyle(sf::Text::Bold);
	bestBadgeText.setFillColor(kCocoa);

	menuHintText.setCharacterSize(13u);
	menuHintText.setStyle(sf::Text::Bold);
	menuHintText.setFillColor(kCreamText);
	menuHintText.setOutlineThickness(1.8f);
	menuHintText.setOutlineColor(kCocoaDark);
	placeText(menuHintText, "Click anywhere on the meadow to make the cat hop", { cx, H - 18.f });

	auto makeBtn = [&](std::optional<Button>& b, const std::string& label, sf::Vector2f pos,
		sf::Vector2f sz, unsigned int fs, ButtonStyle style, ButtonTheme theme, ButtonIcon icon,
		const std::string& sub = "", bool leaves = false) {
			b.emplace(hudFont, label, pos, sz, fs);
			b->setStyle(style);
			b->setTheme(theme);
			b->setIcon(icon);
			b->setShowLeaves(leaves);
			if (!sub.empty()) b->setSubtext(sub);
		};

	// Main Menu — wooden-sign leaf-sprouted pill stack + top-right round Sound circle
	makeBtn(btnPlay, "Play", { cx, 266.f }, { 256.f, 46.f }, 24u, ButtonStyle::WoodLeafPill, ButtonTheme::AmberPlay, ButtonIcon::Play, "", true);
	makeBtn(btnLeaderboard, "Leaderboard", { cx, 324.f }, { 256.f, 44.f }, 19u, ButtonStyle::WoodLeafPill, ButtonTheme::Cream, ButtonIcon::Trophy, "", true);
	makeBtn(btnSettings, "Settings", { cx, 380.f }, { 256.f, 44.f }, 20u, ButtonStyle::WoodLeafPill, ButtonTheme::Cream, ButtonIcon::Gear, "", true);
	makeBtn(btnExit, "Exit", { cx, 436.f }, { 256.f, 44.f }, 20u, ButtonStyle::WoodLeafPill, ButtonTheme::Cream, ButtonIcon::Exit, "", true);
	makeBtn(btnMenuMute, "", { W - 52.f, 50.f }, { 62.f, 62.f }, 18u, ButtonStyle::RoundCream, ButtonTheme::Cream, ButtonIcon::Sound);
	btnMenuMute->setShowShimmer(true);

	// Select Difficulty — glossy jelly pills inside warm cream card
	makeBtn(btnEasy, "Easy", { cx, 230.f }, { 370.f, 50.f }, 21u, ButtonStyle::JellyPill, ButtonTheme::Green, ButtonIcon::Leaf, "Calm Breeze");
	makeBtn(btnMedium, "Medium", { cx, 298.f }, { 370.f, 50.f }, 21u, ButtonStyle::JellyPill, ButtonTheme::Gold, ButtonIcon::Star, "Brisk Trail");
	makeBtn(btnHard, "Hard", { cx, 366.f }, { 370.f, 50.f }, 21u, ButtonStyle::JellyPill, ButtonTheme::Pink, ButtonIcon::Flame, "Wild Gale");
	makeBtn(btnLevelBack, "Back", { cx, 446.f }, { 196.f, 44.f }, 19u, ButtonStyle::JellyPill, ButtonTheme::Sky, ButtonIcon::Back);

	// Settings
	volumeLabelText.setCharacterSize(16u);
	volumeLabelText.setStyle(sf::Text::Bold);
	volumeLabelText.setFillColor(kCocoa);
	makeBtn(btnMuteMusic, "Music: ON", { cx, 224.f }, { 346.f, 48.f }, 19u, ButtonStyle::JellyPill, ButtonTheme::Green, ButtonIcon::Music);
	makeBtn(btnMuteSfx, "Sound FX: ON", { cx, 292.f }, { 346.f, 48.f }, 19u, ButtonStyle::JellyPill, ButtonTheme::Green, ButtonIcon::Sound);
	makeBtn(btnVolDown, "", { cx - 150.f, 364.f }, { 48.f, 44.f }, 18u, ButtonStyle::JellyPill, ButtonTheme::Gold, ButtonIcon::Minus);
	makeBtn(btnVolUp, "", { cx + 150.f, 364.f }, { 48.f, 44.f }, 18u, ButtonStyle::JellyPill, ButtonTheme::Gold, ButtonIcon::Plus);
	makeBtn(btnSettingsBack, "Back", { cx, 448.f }, { 196.f, 44.f }, 19u, ButtonStyle::JellyPill, ButtonTheme::Sky, ButtonIcon::Back);

	// Leaderboard
	lbColumnHeader.setString("RANK             PLAYER                                                                                         SCORE");
	lbColumnHeader.setCharacterSize(13u);
	lbColumnHeader.setStyle(sf::Text::Bold);
	lbColumnHeader.setFillColor(kRusset);
	lbColumnHeader.setPosition({ cx - 266.f, 198.f });
	makeBtn(btnTabEasy, "Easy", { cx - 178.f, 166.f }, { 154.f, 38.f }, 16u, ButtonStyle::JellyPill, ButtonTheme::Green, ButtonIcon::None);
	makeBtn(btnTabMedium, "Medium", { cx,         166.f }, { 154.f, 38.f }, 16u, ButtonStyle::JellyPill, ButtonTheme::CreamInactive, ButtonIcon::None);
	makeBtn(btnTabHard, "Hard", { cx + 178.f, 166.f }, { 154.f, 38.f }, 16u, ButtonStyle::JellyPill, ButtonTheme::CreamInactive, ButtonIcon::None);
	makeBtn(btnLeaderboardBack, "Back", { cx,         496.f }, { 196.f, 42.f }, 18u, ButtonStyle::JellyPill, ButtonTheme::Sky, ButtonIcon::Back);

	// Gameplay HUD & Glossy Squircle Controls (Pause, Slide, Jump)
	modeHudText.setCharacterSize(15u);
	modeHudText.setStyle(sf::Text::Bold);
	modeHudText.setFillColor(kCocoa);

	controlsHintText.setCharacterSize(13u);
	controlsHintText.setStyle(sf::Text::Bold);
	controlsHintText.setFillColor(kCreamText);
	controlsHintText.setOutlineThickness(1.8f);
	controlsHintText.setOutlineColor(kCocoaDark);
	placeText(controlsHintText, "SPACE: Jump   |   DOWN: Slide   |   P / ESC: Pause", { cx, H - 18.f });

	makeBtn(btnPauseHud, "", { W - 46.f, 44.f }, { 54.f, 54.f }, 16u, ButtonStyle::JellySquircle, ButtonTheme::Pink, ButtonIcon::Pause);
	makeBtn(btnSlideHud, "Slide", { 88.f, H - 56.f }, { 118.f, 76.f }, 19u, ButtonStyle::JellySquircle, ButtonTheme::Purple, ButtonIcon::ArrowDown);
	makeBtn(btnJumpHud, "Jump", { W - 88.f, H - 56.f }, { 118.f, 76.f }, 19u, ButtonStyle::JellySquircle, ButtonTheme::Pink, ButtonIcon::ArrowUp);

	// Paused Card Buttons
	pauseInfoText.setCharacterSize(15u);
	pauseInfoText.setStyle(sf::Text::Bold);
	pauseInfoText.setFillColor(kCocoa);
	makeBtn(btnResume, "Resume", { cx, 260.f }, { 304.f, 46.f }, 20u, ButtonStyle::JellyPill, ButtonTheme::Green, ButtonIcon::Play);
	makeBtn(btnRestart, "Restart", { cx, 320.f }, { 304.f, 46.f }, 20u, ButtonStyle::JellyPill, ButtonTheme::Gold, ButtonIcon::Restart);
	makeBtn(btnPauseMute, "Music: ON", { cx, 380.f }, { 304.f, 46.f }, 19u, ButtonStyle::JellyPill, ButtonTheme::Sky, ButtonIcon::Music);
	makeBtn(btnPauseMainMenu, "Home", { cx, 440.f }, { 304.f, 46.f }, 20u, ButtonStyle::JellyPill, ButtonTheme::Pink, ButtonIcon::Home);

	// Game Over Texts (buttons configured cleanly inside triggerGameOver)
	finalScoreText.setCharacterSize(15u);
	finalScoreText.setStyle(sf::Text::Bold);
	finalScoreText.setFillColor(kCocoa);

	newRecordText.setCharacterSize(18u);
	newRecordText.setStyle(sf::Text::Bold);
	newRecordText.setFillColor(kCocoa);

	nameHintText.setCharacterSize(12u);
	nameHintText.setStyle(sf::Text::Bold);
	nameHintText.setFillColor(kRusset);
	placeText(nameHintText, "Type your name & press Enter to save", { cx, 356.f });

	nameInputText.setCharacterSize(20u);
	nameInputText.setStyle(sf::Text::Bold);
	nameInputText.setFillColor(kCocoaDark);

	refreshSettingsUi();
	refreshLeaderboardUi(Difficulty::Easy);
	refreshBestBadge();
}

void Game::refreshBestBadge()
{
	const int overallBest = std::max({
		leaderboard.getBestScore(Difficulty::Easy),
		leaderboard.getBestScore(Difficulty::Medium),
		leaderboard.getBestScore(Difficulty::Hard)
		});
	placeText(bestBadgeText, "BEST  " + std::to_string(overallBest), { static_cast<float>(WIN_WIDTH) - 166.f, 50.f });
}

void Game::refreshSettingsUi()
{
	const bool mMuted = audio.isMusicMuted();
	const bool sMuted = audio.isSfxMuted();

	if (btnMuteMusic) {
		btnMuteMusic->setText(mMuted ? "Music: MUTED" : "Music: ON");
		btnMuteMusic->setTheme(mMuted ? ButtonTheme::Pink : ButtonTheme::Green);
	}
	if (btnMuteSfx) {
		btnMuteSfx->setText(sMuted ? "Sound FX: MUTED" : "Sound FX: ON");
		btnMuteSfx->setTheme(sMuted ? ButtonTheme::Pink : ButtonTheme::Green);
	}
	if (btnPauseMute) {
		btnPauseMute->setText(mMuted ? "Music: MUTED" : "Music: ON");
		btnPauseMute->setTheme(mMuted ? ButtonTheme::Pink : ButtonTheme::Sky);
	}
	if (btnMenuMute) {
		btnMenuMute->setIcon(mMuted ? ButtonIcon::SoundOff : ButtonIcon::Sound);
		btnMenuMute->setShowShimmer(!mMuted);
	}

	const int vol = static_cast<int>(std::round(audio.getMusicVolume()));
	placeText(volumeLabelText, mMuted ? "MUTED" : std::to_string(vol) + "%", { WIN_WIDTH * 0.5f, 350.f });
}

void Game::refreshLeaderboardUi(Difficulty tab)
{
	leaderboardTab = tab;
	btnTabEasy->setTheme(tab == Difficulty::Easy ? ButtonTheme::Green : ButtonTheme::CreamInactive);
	btnTabEasy->setActive(tab == Difficulty::Easy);
	btnTabMedium->setTheme(tab == Difficulty::Medium ? ButtonTheme::Gold : ButtonTheme::CreamInactive);
	btnTabMedium->setActive(tab == Difficulty::Medium);
	btnTabHard->setTheme(tab == Difficulty::Hard ? ButtonTheme::Pink : ButtonTheme::CreamInactive);
	btnTabHard->setActive(tab == Difficulty::Hard);

	lbRowPositions.clear(); lbRankTexts.clear(); lbNameTexts.clear(); lbScoreTexts.clear();
	const float cx = WIN_WIDTH * 0.5f;
	const auto entries = leaderboard.getTopScores(leaderboardTab);

	for (std::size_t i = 0; i < 5; ++i)
	{
		const float rowY = 242.f + i * 44.f;
		lbRowPositions.push_back({ cx, rowY });

		sf::Text rTxt(hudFont, i < 3 ? std::to_string(i + 1) : "#" + std::to_string(i + 1), i < 3 ? 13u : 15u);
		rTxt.setStyle(sf::Text::Bold);
		rTxt.setFillColor(i < 3 ? kCreamText : kRusset);
		placeText(rTxt, i < 3 ? std::to_string(i + 1) : "#" + std::to_string(i + 1),
			{ cx - 246.f, i < 3 ? rowY + 2.f : rowY - 1.f });
		lbRankTexts.push_back(rTxt);

		sf::Text nTxt(hudFont, (i < entries.size()) ? entries[i].playerName : "-", 17u);
		nTxt.setStyle(sf::Text::Bold);
		nTxt.setFillColor(kCocoa);
		nTxt.setPosition({ cx - 188.f, rowY - 10.f });
		lbNameTexts.push_back(nTxt);

		sf::Text sTxt(hudFont, (i < entries.size()) ? std::to_string(entries[i].score) : "-", 18u);
		sTxt.setStyle(sf::Text::Bold);
		sTxt.setFillColor(i == 0 ? sf::Color(186, 108, 12) : kCocoa);
		sTxt.setPosition({ cx + 260.f - sTxt.getLocalBounds().size.x, rowY - 11.f });
		lbScoreTexts.push_back(sTxt);
	}
}

// ============================================================================
// 4. STATE TRANSITIONS
// ============================================================================
void Game::startNewRun(Difficulty difficulty)
{
	currentDifficulty = difficulty;
	moveGround_speed = (difficulty == Difficulty::Easy) ? 270 : (difficulty == Difficulty::Medium) ? 360 : 460;
	moveScenery_speed = (difficulty == Difficulty::Easy) ? 100 : (difficulty == Difficulty::Medium) ? 135 : 175;

	cat.emplace();
	spawner.emplace();
	stats = GameplayStats{};
	scoreTimer = 0.f;
	prevCoins = prevFish = 0;
	lastCoinMilestone = 0;
	coinBarFlash = 0.f;
	sparkles.clear();
	audio.resetRunAudio();
	audio.setMood(AudioMood::Playing);
	isNewRecord = scoreSaved = false;

	if (hudFontLoaded) {
		scoreText.setString("SCORE  0");
		coinsText.setString("x 0");
		fishText.setString("x 0");
		placeText(coinProgressText, "COINS  0/100", { 160.f, 87.f });
	}

	ground1_sprite.setPosition({ -3.9f, 470.f });
	ground2_sprite.setPosition({ ground1_sprite.getGlobalBounds().size.x - 10.9f, 470.f });
	scenery1_sprite.setPosition({ -13.f, 185.f });
	scenery2_sprite.setPosition({ scenery1_sprite.getGlobalBounds().size.x - 13.1f, 185.f });

	placeText(modeHudText, LeaderboardManager::difficultyToString(difficulty) +
		"  |  BEST " + std::to_string(leaderboard.getBestScore(difficulty)), { 854.f, 38.f });

	currentState = AppState::Playing;
}

void Game::triggerGameOver()
{
	currentState = AppState::GameOver;
	audio.playCollisionMeow();
	audio.setMood(AudioMood::GameOver);

	const float cx = WIN_WIDTH * 0.5f;
	isNewRecord = leaderboard.qualifiesForTop(currentDifficulty, stats.score);
	scoreSaved = false;

	auto setupBtn = [&](std::optional<Button>& b, const std::string& label, sf::Vector2f pos,
		sf::Vector2f sz, unsigned int fs, ButtonTheme theme, ButtonIcon icon) {
			b.emplace(hudFont, label, pos, sz, fs);
			b->setStyle(ButtonStyle::JellyPill);
			b->setTheme(theme);
			b->setIcon(icon);
		};

	if (isNewRecord) {
		placeText(finalScoreText, "Score: " + std::to_string(stats.score) +
			"   |   Coins: " + std::to_string(stats.coins) + "   |   Fish: " + std::to_string(stats.fish), { cx, 268.f });
		placeText(newRecordText, "NEW HIGH SCORE!", { cx + 38.f, 200.f });
		setupBtn(btnGameOverMenu, "Home", { cx - 122.f, 404.f }, { 210.f, 54.f }, 22u, ButtonTheme::Pink, ButtonIcon::Home);
		setupBtn(btnPlayAgain, "Restart", { cx + 122.f, 404.f }, { 210.f, 54.f }, 22u, ButtonTheme::Green, ButtonIcon::Restart);
		setupBtn(btnGameOverLeaderboard, "Leaderboard", { cx,         472.f }, { 206.f, 38.f }, 16u, ButtonTheme::Gold, ButtonIcon::Trophy);
	}
	else {
		placeText(finalScoreText, "Score: " + std::to_string(stats.score) +
			"   |   Coins: " + std::to_string(stats.coins) + "   |   Fish: " + std::to_string(stats.fish), { cx, 260.f });
		setupBtn(btnGameOverMenu, "Home", { cx - 118.f, 336.f }, { 210.f, 56.f }, 22u, ButtonTheme::Pink, ButtonIcon::Home);
		setupBtn(btnPlayAgain, "Restart", { cx + 118.f, 336.f }, { 210.f, 56.f }, 22u, ButtonTheme::Green, ButtonIcon::Restart);
		setupBtn(btnGameOverLeaderboard, "Leaderboard", { cx,         414.f }, { 206.f, 40.f }, 16u, ButtonTheme::Gold, ButtonIcon::Trophy);
	}
	updateNameInputDisplay();
}

void Game::commitHighScoreIfNeeded()
{
	if (isNewRecord && !scoreSaved) {
		leaderboard.addScore(playerNameInput, stats.score, currentDifficulty);
		scoreSaved = true;
		placeText(newRecordText, "SAVED TO LEADERBOARD", { WIN_WIDTH * 0.5f + 38.f, 200.f });
		refreshBestBadge();
		updateNameInputDisplay();
	}
}

void Game::updateNameInputDisplay()
{
	const bool blink = !scoreSaved && (std::fmod(cursorTimer, 1.0f) < 0.5f);
	placeText(nameInputText, playerNameInput + (blink ? "_" : ""), { WIN_WIDTH * 0.5f, 318.f });
}

// ============================================================================
// 5. MAIN LOOP, EVENTS, UPDATE & RENDER
// ============================================================================
void Game::startGameLoop()
{
	sf::Clock clock;
	while (win.isOpen())
	{
		sf::Time dt = clock.restart();
		if (dt.asSeconds() > 0.05f) dt = sf::seconds(0.05f);

		while (std::optional<sf::Event> event = win.pollEvent())
		{
			if (event->is<sf::Event::Closed>()) { win.close(); return; }
			handleEvent(*event);
		}
		update(dt);
		win.clear(sf::Color(58, 178, 255));
		draw();
		win.display();
	}
}

void Game::handleEvent(const sf::Event& event)
{
	if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
	{
		const sf::Vector2f pos = win.mapPixelToCoords(moved->position);
		bool hovered = false;

		if (currentState == AppState::MainMenu)
			hovered = btnPlay->updateHover(pos) || btnLeaderboard->updateHover(pos) ||
			btnSettings->updateHover(pos) || btnExit->updateHover(pos) || btnMenuMute->updateHover(pos);
		else if (currentState == AppState::LevelSelect)
			hovered = btnEasy->updateHover(pos) || btnMedium->updateHover(pos) || btnHard->updateHover(pos) || btnLevelBack->updateHover(pos);
		else if (currentState == AppState::Settings)
			hovered = btnMuteMusic->updateHover(pos) || btnMuteSfx->updateHover(pos) || btnVolDown->updateHover(pos) || btnVolUp->updateHover(pos) || btnSettingsBack->updateHover(pos);
		else if (currentState == AppState::Leaderboard)
			hovered = btnTabEasy->updateHover(pos) || btnTabMedium->updateHover(pos) || btnTabHard->updateHover(pos) || btnLeaderboardBack->updateHover(pos);
		else if (currentState == AppState::Playing)
			hovered = btnPauseHud->updateHover(pos) || btnJumpHud->updateHover(pos) || btnSlideHud->updateHover(pos);
		else if (currentState == AppState::Paused)
			hovered = btnResume->updateHover(pos) || btnRestart->updateHover(pos) || btnPauseMute->updateHover(pos) || btnPauseMainMenu->updateHover(pos);
		else if (currentState == AppState::GameOver)
			hovered = btnPlayAgain->updateHover(pos) || btnGameOverLeaderboard->updateHover(pos) || btnGameOverMenu->updateHover(pos);

		if (hovered) audio.playHoverSound();
	}
	else if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
	{
		if (pressed->button != sf::Mouse::Button::Left) return;
		const sf::Vector2f pos = win.mapPixelToCoords(pressed->position);

		if (currentState == AppState::MainMenu) {
			if (btnPlay->isClicked(pos)) { audio.playClickSound(); currentState = AppState::LevelSelect; }
			else if (btnLeaderboard->isClicked(pos)) { audio.playClickSound(); refreshLeaderboardUi(Difficulty::Easy); currentState = AppState::Leaderboard; }
			else if (btnSettings->isClicked(pos)) { audio.playClickSound(); refreshSettingsUi(); currentState = AppState::Settings; }
			else if (btnExit->isClicked(pos)) { audio.playClickSound(); win.close(); }
			else if (btnMenuMute->isClicked(pos)) { audio.playClickSound(); audio.setMusicMuted(!audio.isMusicMuted()); refreshSettingsUi(); }
			else if (manualHopTimer < 0.f) {
				manualHopTimer = 0.f;
				audio.playJumpSound();
				if (cat) spawnSparkleBurst({ cat->cat_sprite.getPosition().x + 58.f, 512.f }, kGoldTitle, 10);
			}
		}
		else if (currentState == AppState::LevelSelect) {
			if (btnEasy->isClicked(pos)) { audio.playClickSound(); startNewRun(Difficulty::Easy); }
			else if (btnMedium->isClicked(pos)) { audio.playClickSound(); startNewRun(Difficulty::Medium); }
			else if (btnHard->isClicked(pos)) { audio.playClickSound(); startNewRun(Difficulty::Hard); }
			else if (btnLevelBack->isClicked(pos)) { audio.playClickSound(); currentState = AppState::MainMenu; }
		}
		else if (currentState == AppState::Settings) {
			if (btnMuteMusic->isClicked(pos)) { audio.playClickSound(); audio.setMusicMuted(!audio.isMusicMuted()); refreshSettingsUi(); }
			else if (btnMuteSfx->isClicked(pos)) { bool m = !audio.isSfxMuted(); audio.setSfxMuted(m); if (!m) audio.playClickSound(); refreshSettingsUi(); }
			else if (btnVolDown->isClicked(pos)) { audio.playClickSound(); audio.setMusicVolume(audio.getMusicVolume() - 20.f); refreshSettingsUi(); }
			else if (btnVolUp->isClicked(pos)) { audio.playClickSound(); audio.setMusicVolume(audio.getMusicVolume() + 20.f); refreshSettingsUi(); }
			else if (btnSettingsBack->isClicked(pos)) { audio.playClickSound(); currentState = AppState::MainMenu; }
		}
		else if (currentState == AppState::Leaderboard) {
			if (btnTabEasy->isClicked(pos)) { audio.playClickSound(); refreshLeaderboardUi(Difficulty::Easy); }
			else if (btnTabMedium->isClicked(pos)) { audio.playClickSound(); refreshLeaderboardUi(Difficulty::Medium); }
			else if (btnTabHard->isClicked(pos)) { audio.playClickSound(); refreshLeaderboardUi(Difficulty::Hard); }
			else if (btnLeaderboardBack->isClicked(pos)) { audio.playClickSound(); currentState = AppState::MainMenu; }
		}
		else if (currentState == AppState::Playing) {
			if (btnPauseHud->isClicked(pos)) {
				audio.playClickSound();
				audio.setMood(AudioMood::Paused);
				refreshSettingsUi();
				currentState = AppState::Paused;
			}
			else if (btnSlideHud->isClicked(pos) && cat) {
				if (cat->getState() != CatState::Sliding) audio.playSlideSound();
				cat->setState(CatState::Sliding);
			}
			else if (btnJumpHud->isClicked(pos) && cat) {
				if (cat->getState() != CatState::Jumping) audio.playJumpSound();
				cat->setState(CatState::Jumping);
			}
			else if (cat && cat->getState() != CatState::Jumping) {
				cat->setState(CatState::Jumping);
				audio.playJumpSound();
			}
		}
		else if (currentState == AppState::Paused) {
			if (btnResume->isClicked(pos)) { audio.playClickSound(); audio.setMood(AudioMood::Playing); currentState = AppState::Playing; }
			else if (btnRestart->isClicked(pos)) { audio.playClickSound(); startNewRun(currentDifficulty); }
			else if (btnPauseMute->isClicked(pos)) { audio.playClickSound(); audio.setMusicMuted(!audio.isMusicMuted()); refreshSettingsUi(); }
			else if (btnPauseMainMenu->isClicked(pos)) { audio.playClickSound(); audio.setMood(AudioMood::Menu); refreshBestBadge(); currentState = AppState::MainMenu; }
		}
		else if (currentState == AppState::GameOver) {
			if (btnPlayAgain->isClicked(pos)) { audio.playClickSound(); commitHighScoreIfNeeded(); startNewRun(currentDifficulty); }
			else if (btnGameOverLeaderboard->isClicked(pos)) { audio.playClickSound(); commitHighScoreIfNeeded(); audio.setMood(AudioMood::Menu); refreshLeaderboardUi(currentDifficulty); currentState = AppState::Leaderboard; }
			else if (btnGameOverMenu->isClicked(pos)) { audio.playClickSound(); commitHighScoreIfNeeded(); audio.setMood(AudioMood::Menu); refreshBestBadge(); currentState = AppState::MainMenu; }
		}
	}
	else if (const auto* text = event.getIf<sf::Event::TextEntered>())
	{
		if (currentState == AppState::GameOver && isNewRecord && !scoreSaved) {
			const char32_t ch = text->unicode;
			if (ch == 8 && !playerNameInput.empty()) { playerNameInput.pop_back(); updateNameInputDisplay(); }
			else if (ch == 13) { audio.playClickSound(); commitHighScoreIfNeeded(); }
			else if (ch >= 32 && ch < 127 && playerNameInput.size() < 14) { playerNameInput.push_back(static_cast<char>(ch)); updateNameInputDisplay(); }
		}
	}
	else if (const auto* key = event.getIf<sf::Event::KeyPressed>())
	{
		if (currentState == AppState::Playing) {
			if (key->code == sf::Keyboard::Key::Space || key->code == sf::Keyboard::Key::Up) {
				if (cat && cat->getState() != CatState::Jumping) audio.playJumpSound();
				if (cat) cat->setState(CatState::Jumping);
			}
			else if (key->code == sf::Keyboard::Key::Down && cat) {
				if (cat->getState() != CatState::Sliding) audio.playSlideSound();
				cat->setState(CatState::Sliding);
			}
			else if (key->code == sf::Keyboard::Key::P || key->code == sf::Keyboard::Key::Escape) {
				audio.playClickSound(); audio.setMood(AudioMood::Paused); refreshSettingsUi(); currentState = AppState::Paused;
			}
		}
		else if (currentState == AppState::Paused && (key->code == sf::Keyboard::Key::P || key->code == sf::Keyboard::Key::Escape)) {
			audio.playClickSound(); audio.setMood(AudioMood::Playing); currentState = AppState::Playing;
		}
		else if ((currentState == AppState::LevelSelect || currentState == AppState::Settings || currentState == AppState::Leaderboard) && key->code == sf::Keyboard::Key::Escape) {
			audio.playClickSound(); currentState = AppState::MainMenu;
		}
	}
}

void Game::update(sf::Time& dt)
{
	const float fdt = dt.asSeconds();
	audio.update(fdt);
	updateAllButtons(fdt);

	if (currentState == AppState::MainMenu || currentState == AppState::LevelSelect ||
		currentState == AppState::Settings || currentState == AppState::Leaderboard)
	{
		moveGround(dt, 140.f);
		moveScenery(dt, 42.f);
		updateLiveMenu(fdt);
		return;
	}

	if (currentState == AppState::GameOver) {
		if (isNewRecord && !scoreSaved) { cursorTimer += fdt; updateNameInputDisplay(); }
		return;
	}
	if (currentState != AppState::Playing || !cat || !spawner) return;

	cat->update();
	spawner->update(fdt, static_cast<float>(moveGround_speed), *cat, stats);
	if (stats.isGameOver) {
		if (hudFontLoaded) {
			scoreText.setString("SCORE  " + std::to_string(stats.score));
			coinsText.setString("x " + std::to_string(stats.coins));
			fishText.setString("x " + std::to_string(stats.fish));
		}
		triggerGameOver();
		return;
	}

	// Track coins & fish collected on the course
	if (stats.coins > prevCoins) {
		audio.playCoinSound();
		prevCoins = stats.coins;
		spawnSparkleBurst({ 256.f, 38.f }, sf::Color(255, 224, 68), 6);
	}
	if (stats.fish > prevFish) {
		audio.playFishSound();
		prevFish = stats.fish;
	}

	scoreTimer += fdt;
	while (scoreTimer >= 0.1f) { stats.score += 1; scoreTimer -= 0.1f; }

	// Coin meter: fills every 100 collected coins, flashes with sparkles, and resets to 0/100
	const int milestone = stats.coins / 100;
	if (milestone > lastCoinMilestone) {
		lastCoinMilestone = milestone;
		coinBarFlash = 1.f;
		audio.playCoinSound();
		spawnSparkleBurst({ 42.f, 88.f }, sf::Color(255, 224, 68), 14);
		spawnSparkleBurst({ 256.f, 38.f }, sf::Color(255, 236, 112), 10);
	}
	if (coinBarFlash > 0.f)
		coinBarFlash = std::max(0.f, coinBarFlash - fdt * 1.15f);

	for (auto it = sparkles.begin(); it != sparkles.end();) {
		it->life += fdt; it->x += it->vx * fdt; it->y += it->vy * fdt; it->vy += 110.f * fdt;
		if (it->life >= it->maxLife) it = sparkles.erase(it); else ++it;
	}

	if (hudFontLoaded) {
		scoreText.setString("SCORE  " + std::to_string(stats.score));
		coinsText.setString("x " + std::to_string(stats.coins));
		fishText.setString("x " + std::to_string(stats.fish));
		if (coinBarFlash > 0.35f)
			placeText(coinProgressText, "100 COINS!", { 160.f, 87.f });
		else
			placeText(coinProgressText, "COINS  " + std::to_string(stats.coins % 100) + "/100", { 160.f, 87.f });
	}
	moveGround(dt, static_cast<float>(moveGround_speed));
	moveScenery(dt, static_cast<float>(moveScenery_speed));
}

void Game::draw()
{
	const float cx = WIN_WIDTH * 0.5f;
	const float W = static_cast<float>(WIN_WIDTH);

	// ---- MENU SCREENS (live sunny meadow + cat running behind center UI) ----
	if (currentState == AppState::MainMenu || currentState == AppState::LevelSelect ||
		currentState == AppState::Settings || currentState == AppState::Leaderboard)
	{
		drawLiveMenuWorld();
		drawCornerMeadowBushes();

		if (currentState == AppState::MainMenu)
		{
			// Top-right Best Score cream pill & circular cream sound toggle
			drawCreamPanel(win, { W - 166.f, 50.f }, { 136.f, 38.f }, 19.f, 2.8f, true, false);
			win.draw(bestBadgeText);
			btnMenuMute->draw(win);

			// Wooden sign + peeking smiling orange cat + "PAW VENTURE" title
			drawPawVentureSign({ cx, 162.f });

			// Leaf-sprouted pill stack directly underneath sign
			btnPlay->draw(win);
			btnLeaderboard->draw(win);
			btnSettings->draw(win);
			btnExit->draw(win);

			win.draw(menuHintText);
		}
		else if (currentState == AppState::LevelSelect)
		{
			drawCreamCardHeader(win, panelHeaderText, "Select Difficulty", { cx, 304.f }, { 500.f, 396.f }, 148.f, 38.f, 34u, true);
			btnEasy->draw(win); btnMedium->draw(win); btnHard->draw(win); btnLevelBack->draw(win);
		}
		else if (currentState == AppState::Settings)
		{
			drawCreamCardHeader(win, panelHeaderText, "Settings", { cx, 304.f }, { 500.f, 404.f }, 146.f, 38.f, 36u, true);

			// Matching cream volume groove with green bar & glossy paw thumb knob
			drawCreamPanel(win, { cx, 364.f }, { 228.f, 46.f }, 20.f, 2.6f, false, false);
			const float volFrac = audio.isMusicMuted() ? 0.f : std::clamp(audio.getMusicVolume() / 100.f, 0.f, 1.f);
			const sf::Vector2f barPos{ cx - 88.f, 372.f };
			const float barW = 176.f;
			sf::ConvexShape track = makeRoundedShape({ barW, 8.f }, 4.f, 5);
			track.setPosition(barPos);
			track.setFillColor(sf::Color(224, 188, 158));
			win.draw(track);
			if (volFrac > 0.01f) {
				sf::ConvexShape fill = makeRoundedShape({ barW * volFrac, 8.f }, 4.f, 5);
				fill.setPosition(barPos);
				fill.setFillColor(kGreenAccent);
				win.draw(fill);
			}
			const float knobX = barPos.x + barW * volFrac;
			drawPawPrint(win, { knobX, barPos.y + 4.f }, 12.f, 0.f, kCocoa);
			drawPawPrint(win, { knobX, barPos.y + 3.f }, 9.8f, 0.f, sf::Color(255, 118, 158));
			win.draw(volumeLabelText);

			btnMuteMusic->draw(win); btnMuteSfx->draw(win); btnVolDown->draw(win); btnVolUp->draw(win); btnSettingsBack->draw(win);
		}
		else if (currentState == AppState::Leaderboard)
		{
			drawCreamCardHeader(win, panelHeaderText, "Leaderboard", { cx, 304.f }, { 660.f, 488.f }, 104.f, 38.f, 36u, true);
			win.draw(lbColumnHeader);
			btnTabEasy->draw(win); btnTabMedium->draw(win); btnTabHard->draw(win);

			for (std::size_t i = 0; i < lbRowPositions.size(); ++i) {
				const sf::Color rowCol = (i % 2 == 0) ? sf::Color(252, 232, 206) : sf::Color(246, 222, 192);
				sf::ConvexShape row = makeRoundedShape({ 560.f, 36.f }, 16.f, 8);
				row.setPosition({ lbRowPositions[i].x - 280.f, lbRowPositions[i].y - 18.f });
				row.setFillColor(rowCol);
				row.setOutlineColor(sf::Color(214, 168, 134));
				row.setOutlineThickness(1.6f);
				win.draw(row);

				const sf::Color medalCol = (i == 0) ? sf::Color(246, 178, 36)
					: (i == 1) ? sf::Color(168, 182, 198)
					: (i == 2) ? sf::Color(198, 116, 62)
					: sf::Color(226, 192, 162);
				if (i < 3) {
					drawPawPrint(win, { cx - 246.f, lbRowPositions[i].y + 1.f }, 18.f, -6.f, kCocoa);
					drawPawPrint(win, { cx - 246.f, lbRowPositions[i].y }, 16.f, -6.f, medalCol);
				}
				else {
					sf::CircleShape medal(11.f, 18);
					medal.setOrigin({ 11.f, 11.f });
					medal.setPosition({ cx - 246.f, lbRowPositions[i].y });
					medal.setFillColor(medalCol);
					win.draw(medal);
				}

				win.draw(lbRankTexts[i]);
				win.draw(lbNameTexts[i]);
				win.draw(lbScoreTexts[i]);
			}
			btnLeaderboardBack->draw(win);
		}
		return;
	}

	// ---- ACTIVE GAMEPLAY WORLD + SEPARATE COINS PILL + COIN PROGRESS BAR ----
	win.draw(bg_sprite); win.draw(scenery1_sprite); win.draw(scenery2_sprite);
	win.draw(ground1_sprite); win.draw(ground2_sprite);
	if (spawner) spawner->render(win);
	if (cat) win.draw(cat->cat_sprite);

	// Top HUD row: Score | Coins (separate) | Fish | Difficulty & Best
	drawCreamPanel(win, { 118.f, 38.f }, { 196.f, 40.f }, 20.f, 2.8f, true, false);
	drawCreamPanel(win, { 296.f, 38.f }, { 132.f, 40.f }, 20.f, 2.8f, true, false);
	drawCreamPanel(win, { 442.f, 38.f }, { 132.f, 40.f }, 20.f, 2.8f, true, false);
	drawCreamPanel(win, { 854.f, 38.f }, { 226.f, 38.f }, 19.f, 2.8f, true, false);

	drawMiniCoinIcon(win, { 256.f, 38.f }, 12.f);
	win.draw(fishTail);
	win.draw(fishBody);

	// Separate 100-Coin Progress Bar (below Score & Coins, driven by collected coins)
	const float coinFill = (coinBarFlash > 0.35f) ? 1.f : (static_cast<float>(stats.coins % 100) / 100.f);
	drawCoinProgressBar(win, { 150.f, 88.f }, { 220.f, 32.f }, 21.f, coinFill, coinBarFlash);

	if (hudFontLoaded) {
		win.draw(scoreText);
		win.draw(coinsText);
		win.draw(fishText);
		win.draw(coinProgressText);
	}
	for (const auto& sp : sparkles) {
		const float fade = 1.f - (sp.life / sp.maxLife);
		sf::CircleShape p(sp.r * fade, 10);
		p.setOrigin({ sp.r * fade, sp.r * fade });
		p.setPosition({ sp.x, sp.y });
		p.setFillColor(sf::Color(sp.color.r, sp.color.g, sp.color.b, static_cast<std::uint8_t>(240 * fade)));
		win.draw(p);
	}
	win.draw(modeHudText);
	win.draw(controlsHintText);

	if (currentState == AppState::Playing)
	{
		btnPauseHud->draw(win);
		btnSlideHud->draw(win);
		btnJumpHud->draw(win);
	}
	else if (currentState == AppState::Paused)
	{
		win.draw(overlayBackdrop);
		drawCreamCardHeader(win, panelHeaderText, "Paused", { cx, 304.f }, { 476.f, 416.f }, 138.f, 38.f, 38u, true);
		drawCreamPanel(win, { cx, 194.f }, { 376.f, 36.f }, 18.f, 2.4f, false, false);
		placeText(pauseInfoText, "Score: " + std::to_string(stats.score) +
			"   |   Coins: " + std::to_string(stats.coins) + "   |   Fish: " + std::to_string(stats.fish), { cx, 193.f });
		win.draw(pauseInfoText);
		btnResume->draw(win); btnRestart->draw(win); btnPauseMute->draw(win); btnPauseMainMenu->draw(win);
	}
	else if (currentState == AppState::GameOver)
	{
		win.draw(overlayBackdrop);
		if (isNewRecord) {
			drawCreamCardHeader(win, panelHeaderText, "Game Over", { cx, 304.f }, { 580.f, 444.f }, 126.f, 42.f, 40u, true);

			// Plush cream banner bar + overlapping pink-and-chocolate paw medallion
			drawPawBannerBar(win, { cx + 22.f, 200.f }, { 414.f, 52.f }, 46.f);
			win.draw(newRecordText);

			drawCreamPanel(win, { cx, 268.f }, { 404.f, 34.f }, 17.f, 2.4f, false, false);
			win.draw(finalScoreText);

			// Cream Name Input field with chocolate/green border
			sf::ConvexShape inputBox = makeRoundedShape({ 336.f, 44.f }, 18.f, 10);
			inputBox.setOrigin({ 168.f, 22.f });
			inputBox.setPosition({ cx, 318.f });
			inputBox.setFillColor(sf::Color(255, 252, 245));
			inputBox.setOutlineColor(scoreSaved ? kGreenAccent : kCocoa);
			inputBox.setOutlineThickness(3.f);
			win.draw(inputBox);
			win.draw(nameInputText);
			if (!scoreSaved) win.draw(nameHintText);
		}
		else {
			// Warm cream rounded Game Over card with peach corner paws + Home/Restart jelly pills
			drawCreamCardHeader(win, panelHeaderText, "Game Over", { cx, 304.f }, { 540.f, 316.f }, 200.f, 48.f, 46u, true);
			drawCreamPanel(win, { cx, 260.f }, { 404.f, 34.f }, 17.f, 2.4f, false, false);
			win.draw(finalScoreText);
		}
		btnGameOverMenu->draw(win);
		btnPlayAgain->draw(win);
		btnGameOverLeaderboard->draw(win);
	}
}


// ============================================================================
// 6. PARALLAX SCROLLING
// ============================================================================
void Game::moveGround(sf::Time& dt, float speed)
{
	ground1_sprite.move({ -speed * dt.asSeconds(), 0.f });
	ground2_sprite.move({ -speed * dt.asSeconds(), 0.f });

	if (ground1_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x < 0)
		ground1_sprite.setPosition({ ground2_sprite.getGlobalBounds().position.x + ground2_sprite.getGlobalBounds().size.x - 7.f, 470.f });
	if (ground2_sprite.getGlobalBounds().position.x + ground2_sprite.getGlobalBounds().size.x < 0)
		ground2_sprite.setPosition({ ground1_sprite.getGlobalBounds().position.x + ground1_sprite.getGlobalBounds().size.x - 7.f, 470.f });
}

void Game::moveScenery(sf::Time& dt, float speed)
{
	scenery1_sprite.move({ -speed * dt.asSeconds(), 0.f });
	scenery2_sprite.move({ -speed * dt.asSeconds(), 0.f });

	if (scenery1_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x < 0)
		scenery1_sprite.setPosition({ scenery2_sprite.getGlobalBounds().position.x + scenery2_sprite.getGlobalBounds().size.x - 0.1f, 185.f });
	if (scenery2_sprite.getGlobalBounds().position.x + scenery2_sprite.getGlobalBounds().size.x < 0)
		scenery2_sprite.setPosition({ scenery1_sprite.getGlobalBounds().position.x + scenery1_sprite.getGlobalBounds().size.x - 0.1f, 185.f });
}