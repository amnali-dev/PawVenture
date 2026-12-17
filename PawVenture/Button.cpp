#include "Button.h"
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <vector>

namespace
{
	constexpr float kPi = 3.14159265358979323846f;
	const sf::Color kCocoa(112, 52, 22);
	const sf::Color kCocoaDark(78, 34, 14);
	const sf::Color kCreamTop(255, 248, 232);
	const sf::Color kCreamBot(248, 228, 200);
	const sf::Color kPeachLip(240, 200, 168);

	std::uint8_t lerpByte(std::uint8_t a, std::uint8_t b, float t)
	{
		return static_cast<std::uint8_t>(std::clamp(a + (b - a) * t, 0.f, 255.f));
	}

	void appendRoundedPoints(std::vector<sf::Vector2f>& pts, sf::Vector2f pos, sf::Vector2f size, float r, int seg)
	{
		r = std::clamp(r, 0.f, std::min(size.x, size.y) * 0.5f);
		const sf::Vector2f centers[4] = {
			{ pos.x + size.x - r, pos.y + r },
			{ pos.x + size.x - r, pos.y + size.y - r },
			{ pos.x + r,          pos.y + size.y - r },
			{ pos.x + r,          pos.y + r }
		};
		const float startDeg[4] = { -90.f, 0.f, 90.f, 180.f };

		pts.clear();
		pts.reserve(static_cast<std::size_t>(seg * 4));
		for (int c = 0; c < 4; ++c)
		{
			for (int s = 0; s < seg; ++s)
			{
				const float rad = (startDeg[c] + 90.f * (static_cast<float>(s) / seg)) * (kPi / 180.f);
				pts.push_back({ centers[c].x + std::cos(rad) * r, centers[c].y + std::sin(rad) * r });
			}
		}
	}

	// Generates smooth plump superellipse points (candy ovals & squircles)
	void appendSuperellipsePoints(std::vector<sf::Vector2f>& pts, sf::Vector2f center,
		float hw, float hh, float power, int segs = 44)
	{
		pts.clear();
		pts.reserve(static_cast<std::size_t>(segs));
		const float exp = 2.f / std::max(0.8f, power);
		for (int i = 0; i < segs; ++i)
		{
			const float a = (static_cast<float>(i) / segs) * 2.f * kPi;
			const float cs = std::cos(a), sn = std::sin(a);
			const float x = (cs >= 0.f ? 1.f : -1.f) * std::pow(std::fabs(cs), exp) * hw;
			const float y = (sn >= 0.f ? 1.f : -1.f) * std::pow(std::fabs(sn), exp) * hh;
			pts.push_back({ center.x + x, center.y + y });
		}
	}

	void drawFlatPolygon(sf::RenderWindow& win, const std::vector<sf::Vector2f>& pts, sf::Vector2f center, sf::Color col)
	{
		if (pts.size() < 3) return;
		sf::VertexArray tris(sf::PrimitiveType::Triangles);
		for (std::size_t i = 0; i < pts.size(); ++i)
		{
			tris.append({ center, col });
			tris.append({ pts[i], col });
			tris.append({ pts[(i + 1) % pts.size()], col });
		}
		win.draw(tris);
	}

	void drawVertGradPolygon(sf::RenderWindow& win, const std::vector<sf::Vector2f>& pts, sf::Vector2f center,
		float topY, float botY, sf::Color topCol, sf::Color botCol)
	{
		if (pts.size() < 3) return;
		const float span = std::max(1.f, botY - topY);
		auto colAt = [&](float y) { return lerpColor(topCol, botCol, (y - topY) / span); };
		const sf::Color cCol = colAt(center.y);
		sf::VertexArray tris(sf::PrimitiveType::Triangles);
		for (std::size_t i = 0; i < pts.size(); ++i)
		{
			const sf::Vector2f& p1 = pts[i];
			const sf::Vector2f& p2 = pts[(i + 1) % pts.size()];
			tris.append({ center, cCol });
			tris.append({ p1, colAt(p1.y) });
			tris.append({ p2, colAt(p2.y) });
		}
		win.draw(tris);
	}

	void drawCenteredCircle(sf::RenderWindow& win, sf::Vector2f center, float r, sf::Color col,
		sf::Vector2f scale = { 1.f, 1.f }, float deg = 0.f)
	{
		sf::CircleShape c(r, 24);
		c.setOrigin({ r, r });
		c.setScale(scale);
		c.setRotation(sf::degrees(deg));
		c.setPosition(center);
		c.setFillColor(col);
		win.draw(c);
	}

	void drawThickArc(sf::RenderWindow& win, sf::Vector2f center, float innerR, float outerR,
		float startDeg, float endDeg, int segs, sf::Color col)
	{
		sf::VertexArray arr(sf::PrimitiveType::TriangleStrip, static_cast<std::size_t>((segs + 1) * 2));
		for (int i = 0; i <= segs; ++i)
		{
			const float rad = (startDeg + (endDeg - startDeg) * (static_cast<float>(i) / segs)) * (kPi / 180.f);
			const float cx = std::cos(rad), sy = std::sin(rad);
			arr[static_cast<std::size_t>(i * 2)].position = { center.x + cx * outerR, center.y + sy * outerR };
			arr[static_cast<std::size_t>(i * 2)].color = col;
			arr[static_cast<std::size_t>(i * 2 + 1)].position = { center.x + cx * innerR, center.y + sy * innerR };
			arr[static_cast<std::size_t>(i * 2 + 1)].color = col;
		}
		win.draw(arr);
	}

	void drawBar(sf::RenderWindow& win, sf::Vector2f center, sf::Vector2f size, sf::Color col, float angleDeg = 0.f)
	{
		sf::ConvexShape s = makeRoundedShape(size, std::min(size.x, size.y) * 0.44f, 6);
		s.setOrigin({ size.x * 0.5f, size.y * 0.5f });
		s.setPosition(center);
		s.setRotation(sf::degrees(angleDeg));
		s.setFillColor(col);
		win.draw(s);
	}

	void drawStrokeLine(sf::RenderWindow& win, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color col)
	{
		const sf::Vector2f d = b - a;
		const float len = std::sqrt(d.x * d.x + d.y * d.y);
		if (len < 0.01f) return;
		const float angle = std::atan2(d.y, d.x) * (180.f / kPi);
		drawBar(win, (a + b) * 0.5f, { len + thickness * 0.4f, thickness }, col, angle);
	}

	void drawLeafLobe(sf::RenderWindow& win, sf::Vector2f base, float angleDeg, float len, float wid,
		sf::Color fill, sf::Color outlineCol)
	{
		const float rad = angleDeg * (kPi / 180.f);
		const sf::Vector2f tipDir{ std::cos(rad), std::sin(rad) };
		const sf::Vector2f center = base + tipDir * (len * 0.5f);

		sf::CircleShape outer(len * 0.5f + 2.f, 16);
		outer.setOrigin({ len * 0.5f + 2.f, len * 0.5f + 2.f });
		outer.setScale({ 1.f, (wid + 4.f) / (len + 4.f) });
		outer.setRotation(sf::degrees(angleDeg));
		outer.setPosition(center);
		outer.setFillColor(outlineCol);
		win.draw(outer);

		sf::CircleShape inner(len * 0.5f, 16);
		inner.setOrigin({ len * 0.5f, len * 0.5f });
		inner.setScale({ 1.f, wid / len });
		inner.setRotation(sf::degrees(angleDeg));
		inner.setPosition(center);
		inner.setFillColor(fill);
		win.draw(inner);

		// Delicate center vein highlight
		drawStrokeLine(win, base + tipDir * (len * 0.14f), base + tipDir * (len * 0.72f), 1.4f,
			lerpColor(fill, sf::Color(255, 255, 210), 0.38f));
	}

	// Builds plump rounded heart/bean palm pad for the high-score medallion paw
	void drawChocolatePalmPad(sf::RenderWindow& win, sf::Vector2f c, float r)
	{
		const struct Blob { float x, y, rx, ry; } blobs[3] = {
			{ -r * 0.42f,  r * 0.24f, r * 0.58f, r * 0.52f },
			{  r * 0.42f,  r * 0.24f, r * 0.58f, r * 0.52f },
			{  0.f,       -r * 0.20f, r * 0.72f, r * 0.64f }
		};
		for (const auto& b : blobs)
			drawCenteredCircle(win, { c.x + b.x, c.y + b.y }, b.rx, sf::Color(92, 40, 18), { 1.f, b.ry / b.rx });
		for (const auto& b : blobs)
			drawCenteredCircle(win, { c.x + b.x, c.y + b.y - 1.5f }, b.rx * 0.90f, sf::Color(132, 62, 28), { 1.f, b.ry / b.rx });
		// Subtle glossy specular highlight on top-left of palm pad
		drawCenteredCircle(win, { c.x - r * 0.28f, c.y - r * 0.46f }, r * 0.14f, sf::Color(255, 244, 230, 225), { 1.45f, 0.85f }, -26.f);
	}
}

// ============================================================================
// COLOR, PANEL, PAW BANNER, WOODEN SIGN & PEEKING CAT HELPERS
// ============================================================================
sf::Color lerpColor(sf::Color a, sf::Color b, float t)
{
	t = std::clamp(t, 0.f, 1.f);
	return { lerpByte(a.r, b.r, t), lerpByte(a.g, b.g, t), lerpByte(a.b, b.b, t), lerpByte(a.a, b.a, t) };
}

sf::Color shiftHue(sf::Color c, float degDelta, float satScale, float valScale)
{
	const float r = c.r / 255.f, g = c.g / 255.f, b = c.b / 255.f;
	const float mx = std::max({ r, g, b }), mn = std::min({ r, g, b });
	const float d = mx - mn;
	float h = 0.f;
	if (d > 1e-5f) {
		if (mx == r)      h = 60.f * std::fmod(((g - b) / d) + 6.f, 6.f);
		else if (mx == g) h = 60.f * (((b - r) / d) + 2.f);
		else              h = 60.f * (((r - g) / d) + 4.f);
	}
	float s = (mx > 1e-5f) ? (d / mx) : 0.f;
	float v = mx;

	h = std::fmod(h + degDelta, 360.f);
	if (h < 0.f) h += 360.f;
	s = std::clamp(s * satScale, 0.f, 1.f);
	v = std::clamp(v * valScale, 0.f, 1.f);

	const float C = v * s;
	const float X = C * (1.f - std::fabs(std::fmod(h / 60.f, 2.f) - 1.f));
	const float m = v - C;
	float ro = 0.f, go = 0.f, bo = 0.f;
	if (h < 60.f) { ro = C; go = X; bo = 0.f; }
	else if (h < 120.f) { ro = X; go = C; bo = 0.f; }
	else if (h < 180.f) { ro = 0.f; go = C; bo = X; }
	else if (h < 240.f) { ro = 0.f; go = X; bo = C; }
	else if (h < 300.f) { ro = X; go = 0.f; bo = C; }
	else { ro = C; go = 0.f; bo = X; }

	return {
		static_cast<std::uint8_t>(std::clamp((ro + m) * 255.f, 0.f, 255.f)),
		static_cast<std::uint8_t>(std::clamp((go + m) * 255.f, 0.f, 255.f)),
		static_cast<std::uint8_t>(std::clamp((bo + m) * 255.f, 0.f, 255.f)),
		c.a
	};
}

sf::ConvexShape makeRoundedShape(sf::Vector2f size, float radius, int seg)
{
	std::vector<sf::Vector2f> pts;
	appendRoundedPoints(pts, { 0.f, 0.f }, size, radius, seg);
	sf::ConvexShape shape(pts.size());
	for (std::size_t i = 0; i < pts.size(); ++i) shape.setPoint(i, pts[i]);
	return shape;
}

sf::VertexArray makeRoundedGradient(sf::Vector2f pos, sf::Vector2f size, float radius,
	sf::Color topCol, sf::Color botCol, int seg)
{
	sf::VertexArray tris(sf::PrimitiveType::Triangles);
	if (size.x <= 0.f || size.y <= 0.f) return tris;

	std::vector<sf::Vector2f> pts;
	appendRoundedPoints(pts, pos, size, radius, seg);
	const sf::Vector2f c{ pos.x + size.x * 0.5f, pos.y + size.y * 0.5f };
	const sf::Color cCol = lerpColor(topCol, botCol, 0.5f);

	for (std::size_t i = 0; i < pts.size(); ++i) {
		const sf::Vector2f& p1 = pts[i];
		const sf::Vector2f& p2 = pts[(i + 1) % pts.size()];
		tris.append({ c,  cCol });
		tris.append({ p1, lerpColor(topCol, botCol, (p1.y - pos.y) / size.y) });
		tris.append({ p2, lerpColor(topCol, botCol, (p2.y - pos.y) / size.y) });
	}
	return tris;
}

void drawPawPrint(sf::RenderWindow& win, sf::Vector2f center, float size, float angleDeg, sf::Color color)
{
	const float rad = angleDeg * (kPi / 180.f);
	const float cs = std::cos(rad), sn = std::sin(rad);
	auto place = [&](float lx, float ly) -> sf::Vector2f {
		return { center.x + (lx * cs - ly * sn) * size, center.y + (lx * sn + ly * cs) * size };
		};

	sf::CircleShape pad(size * 0.34f, 22);
	pad.setOrigin({ size * 0.34f, size * 0.34f });
	pad.setScale({ 1.18f, 0.88f });
	pad.setPosition(place(0.f, 0.18f));
	pad.setRotation(sf::degrees(angleDeg));
	pad.setFillColor(color);
	win.draw(pad);

	const struct Toe { float x, y, tilt; } toes[4] = {
		{ -0.44f, -0.14f, -30.f },
		{ -0.16f, -0.34f, -10.f },
		{  0.16f, -0.34f,  10.f },
		{  0.44f, -0.14f,  30.f }
	};
	for (const auto& t : toes) {
		sf::CircleShape toe(size * 0.135f, 16);
		toe.setOrigin({ size * 0.135f, size * 0.135f });
		toe.setScale({ 0.88f, 1.15f });
		toe.setPosition(place(t.x, t.y));
		toe.setRotation(sf::degrees(angleDeg + t.tilt));
		toe.setFillColor(color);
		win.draw(toe);
	}
}

void drawCreamPanel(sf::RenderWindow& win, sf::Vector2f center, sf::Vector2f size,
	float radius, float outlineW, bool shadow, bool sidePaws)
{
	const sf::Vector2f topLeft{ center.x - size.x * 0.5f, center.y - size.y * 0.5f };

	if (shadow) {
		sf::ConvexShape sh = makeRoundedShape({ size.x + 6.f, size.y + 6.f }, radius + 3.f, 12);
		sh.setPosition({ topLeft.x - 3.f, topLeft.y + 5.f });
		sh.setFillColor(sf::Color(58, 28, 12, 68));
		win.draw(sh);
	}

	// Outer chocolate border pill
	sf::ConvexShape border = makeRoundedShape({ size.x + outlineW * 2.f, size.y + outlineW * 2.f }, radius + outlineW, 12);
	border.setPosition({ topLeft.x - outlineW, topLeft.y - outlineW });
	border.setFillColor(kCocoa);
	win.draw(border);

	// Soft blush-peach lower inner bevel (matches Game Over reference card!)
	sf::ConvexShape lip = makeRoundedShape(size, radius, 12);
	lip.setPosition(topLeft);
	lip.setFillColor(kPeachLip);
	win.draw(lip);

	// Warm cream face shifted gently up to reveal bevel lip
	const float lipDrop = std::min(7.f, size.y * 0.08f);
	win.draw(makeRoundedGradient(topLeft, { size.x, std::max(8.f, size.y - lipDrop) },
		radius, kCreamTop, kCreamBot, 12));

	// Subtle crisp inner white top shine
	if (size.y >= 42.f) {
		sf::ConvexShape shine = makeRoundedShape({ std::max(20.f, size.x - radius * 1.4f), 4.f }, 2.f, 6);
		shine.setPosition({ topLeft.x + radius * 0.7f, topLeft.y + 4.f });
		shine.setFillColor(sf::Color(255, 255, 255, 130));
		win.draw(shine);
	}

	// Soft peach paw-print watermarks on left & right (exact match to Game Over card!)
	if (sidePaws) {
		const sf::Color wm(244, 198, 168, 210);
		const float pawSz = std::clamp(size.y * 0.115f, 22.f, 34.f);
		drawPawPrint(win, { topLeft.x + 52.f, topLeft.y + 62.f }, pawSz, -18.f, wm);
		drawPawPrint(win, { topLeft.x + size.x - 52.f, topLeft.y + 62.f }, pawSz, 18.f, wm);
	}
}

void drawPawBannerBar(sf::RenderWindow& win, sf::Vector2f barCenter, sf::Vector2f barSize, float pawRadius)
{
	const float outlineW = 3.2f;
	const sf::Vector2f barTL{ barCenter.x - barSize.x * 0.5f, barCenter.y - barSize.y * 0.5f };
	const sf::Vector2f pawCenter{ barTL.x + 8.f, barCenter.y };

	// 1. Soft shadow behind bar + scalloped paw
	sf::ConvexShape bSh = makeRoundedShape({ barSize.x + 8.f, barSize.y + 8.f }, barSize.y * 0.5f + 4.f, 12);
	bSh.setPosition({ barTL.x - 4.f, barTL.y + 4.f });
	bSh.setFillColor(sf::Color(62, 28, 12, 62));
	win.draw(bSh);

	// 2. Horizontal cream bar (chocolate border -> peach bevel -> cream face)
	const float br = barSize.y * 0.5f;
	sf::ConvexShape barOut = makeRoundedShape({ barSize.x + outlineW * 2.f, barSize.y + outlineW * 2.f }, br + outlineW, 12);
	barOut.setPosition({ barTL.x - outlineW, barTL.y - outlineW });
	barOut.setFillColor(kCocoa);
	win.draw(barOut);

	sf::ConvexShape barLip = makeRoundedShape(barSize, br, 12);
	barLip.setPosition(barTL);
	barLip.setFillColor(kPeachLip);
	win.draw(barLip);

	win.draw(makeRoundedGradient(barTL, { barSize.x, barSize.y - 4.f }, br, kCreamTop, kCreamBot, 12));

	sf::ConvexShape barGloss = makeRoundedShape({ barSize.x - 40.f, 6.f }, 3.f, 6);
	barGloss.setPosition({ barTL.x + 20.f, barTL.y + 4.f });
	barGloss.setFillColor(sf::Color(255, 255, 255, 135));
	win.draw(barGloss);

	// 3. Plush Scalloped Fluffy Cat Paw Medallion overlapping left edge
	const struct Lobe { float x, y, r; } lobes[7] = {
		{  0.00f,  0.12f, 0.72f }, // bottom palm puff
		{ -0.46f,  0.14f, 0.44f }, // lower-left cheek
		{  0.46f,  0.14f, 0.44f }, // lower-right cheek
		{ -0.60f, -0.22f, 0.34f }, // outer-left toe fluff
		{ -0.24f, -0.48f, 0.36f }, // inner-left toe fluff
		{  0.24f, -0.48f, 0.36f }, // inner-right toe fluff
		{  0.60f, -0.22f, 0.34f }  // outer-right toe fluff
	};

	// Pass A: Soft drop shadow
	for (const auto& l : lobes)
		drawCenteredCircle(win, { pawCenter.x + l.x * pawRadius, pawCenter.y + l.y * pawRadius + 4.f }, l.r * pawRadius + outlineW, sf::Color(62, 28, 12, 58));
	// Pass B: Thick dark chocolate scalloped outer rim
	for (const auto& l : lobes)
		drawCenteredCircle(win, { pawCenter.x + l.x * pawRadius, pawCenter.y + l.y * pawRadius }, l.r * pawRadius + outlineW, kCocoa);
	// Pass C: Soft peach bevel rim
	for (const auto& l : lobes)
		drawCenteredCircle(win, { pawCenter.x + l.x * pawRadius, pawCenter.y + l.y * pawRadius }, l.r * pawRadius, kPeachLip);
	// Pass D: Puffy cream inner fluff
	for (const auto& l : lobes)
		drawCenteredCircle(win, { pawCenter.x + l.x * pawRadius, pawCenter.y + l.y * pawRadius - 2.f }, l.r * pawRadius - 2.5f, kCreamTop);

	// 4. Glossy chocolate-brown palm pad (lower center)
	drawChocolatePalmPad(win, { pawCenter.x, pawCenter.y + pawRadius * 0.24f }, pawRadius * 0.36f);

	// 5. Four glossy berry-pink toe beans arching above the palm pad
	const struct Bean { float x, y, deg; } beans[4] = {
		{ -0.52f, -0.18f, -28.f },
		{ -0.20f, -0.42f, -10.f },
		{  0.20f, -0.42f,  10.f },
		{  0.52f, -0.18f,  28.f }
	};
	for (const auto& b : beans) {
		const sf::Vector2f bp{ pawCenter.x + b.x * pawRadius, pawCenter.y + b.y * pawRadius };
		const float brR = pawRadius * 0.165f;
		drawCenteredCircle(win, bp, brR + 1.5f, sf::Color(186, 26, 72), { 0.88f, 1.18f }, b.deg);
		drawCenteredCircle(win, { bp.x, bp.y - 0.8f }, brR, sf::Color(248, 62, 114), { 0.86f, 1.14f }, b.deg);
		// Crisp glossy specular dot on top-left of each pink bean
		drawCenteredCircle(win, { bp.x - brR * 0.24f, bp.y - brR * 0.42f }, brR * 0.24f, sf::Color(255, 232, 240, 235));
	}
}
void drawCoinProgressBar(sf::RenderWindow& win, sf::Vector2f barCenter, sf::Vector2f barSize,
	float coinRadius, float progress, float flashT)
{
	progress = std::clamp(progress, 0.f, 1.f);
	flashT = std::clamp(flashT, 0.f, 1.f);

	const float outlineW = 3.0f;
	const sf::Vector2f barTL{ barCenter.x - barSize.x * 0.5f, barCenter.y - barSize.y * 0.5f };
	const sf::Vector2f coinCenter{ barTL.x + 2.f, barCenter.y };
	const float br = barSize.y * 0.5f;

	// 1. Soft drop shadow behind horizontal bar
	sf::ConvexShape bSh = makeRoundedShape({ barSize.x + 6.f, barSize.y + 6.f }, br + 3.f, 12);
	bSh.setPosition({ barTL.x - 3.f, barTL.y + 3.5f });
	bSh.setFillColor(sf::Color(62, 28, 12, 62));
	win.draw(bSh);

	// 2. Cream capsule bar (chocolate rim -> peach bevel -> warm cream interior)
	sf::ConvexShape barOut = makeRoundedShape({ barSize.x + outlineW * 2.f, barSize.y + outlineW * 2.f }, br + outlineW, 12);
	barOut.setPosition({ barTL.x - outlineW, barTL.y - outlineW });
	barOut.setFillColor(kCocoa);
	win.draw(barOut);

	sf::ConvexShape barLip = makeRoundedShape(barSize, br, 12);
	barLip.setPosition(barTL);
	barLip.setFillColor(kPeachLip);
	win.draw(barLip);

	win.draw(makeRoundedGradient(barTL, { barSize.x, barSize.y - 4.f }, br, kCreamTop, kCreamBot, 12));

	// 3. Smooth glossy golden fill emerging cleanly from behind the coin medallion
	const float pad = 3.5f;
	const float fillStartX = barTL.x + coinRadius * 0.52f;
	const float maxFillW = (barTL.x + barSize.x - pad) - fillStartX;
	const float innerH = std::max(8.f, barSize.y - pad * 2.f - 2.f);
	const float fillY = barTL.y + pad;
	const float fillW = maxFillW * progress;

	if (fillW > 2.f)
	{
		const float fr = std::min(innerH * 0.5f, fillW * 0.5f);
		sf::ConvexShape fLip = makeRoundedShape({ fillW, innerH }, fr, 10);
		fLip.setPosition({ fillStartX, fillY + 1.5f });
		fLip.setFillColor(sf::Color(218, 128, 14));
		win.draw(fLip);

		const sf::Color fillTop = lerpColor(sf::Color(255, 228, 72), sf::Color(255, 252, 204), flashT * 0.65f);
		const sf::Color fillBot = lerpColor(sf::Color(246, 156, 18), sf::Color(255, 220, 96), flashT * 0.55f);
		win.draw(makeRoundedGradient({ fillStartX, fillY }, { fillW, innerH - 1.5f }, fr, fillTop, fillBot, 10));

		if (fillW > 22.f) {
			sf::ConvexShape fGloss = makeRoundedShape({ fillW - 14.f, innerH * 0.30f }, innerH * 0.15f, 6);
			fGloss.setPosition({ fillStartX + 7.f, fillY + 2.5f });
			fGloss.setFillColor(sf::Color(255, 255, 255, 132));
			win.draw(fGloss);
		}
	}

	// Subtle top gloss band across the cream bar
	sf::ConvexShape barGloss = makeRoundedShape({ std::max(16.f, barSize.x - 36.f), 5.5f }, 2.75f, 6);
	barGloss.setPosition({ barTL.x + 18.f, barTL.y + 3.5f });
	barGloss.setFillColor(sf::Color(255, 255, 255, 118));
	win.draw(barGloss);

	// 4. Chunky glossy golden coin medallion overlapping the left edge
	drawCenteredCircle(win, { coinCenter.x, coinCenter.y + 3.8f }, coinRadius + outlineW, sf::Color(62, 28, 12, 62));
	drawCenteredCircle(win, coinCenter, coinRadius + outlineW, kCocoa);
	drawCenteredCircle(win, coinCenter, coinRadius, sf::Color(218, 124, 8));
	drawCenteredCircle(win, { coinCenter.x, coinCenter.y - 1.2f }, coinRadius - 1.6f, sf::Color(255, 198, 28));
	drawCenteredCircle(win, { coinCenter.x - 0.8f, coinCenter.y - 2.2f }, coinRadius * 0.86f,
		lerpColor(sf::Color(255, 226, 62), sf::Color(255, 250, 185), flashT * 0.55f));

	// Recessed golden inner dish
	drawCenteredCircle(win, coinCenter, coinRadius * 0.72f, sf::Color(226, 132, 10));
	drawCenteredCircle(win, { coinCenter.x, coinCenter.y - 0.8f }, coinRadius * 0.65f, sf::Color(255, 206, 32));

	// Embossed raised golden paw print
	drawPawPrint(win, { coinCenter.x, coinCenter.y + 1.4f }, coinRadius * 0.96f, 0.f, sf::Color(216, 122, 10));
	drawPawPrint(win, { coinCenter.x - 0.6f, coinCenter.y - 0.8f }, coinRadius * 0.94f, 0.f, sf::Color(255, 244, 128));
	drawPawPrint(win, { coinCenter.x, coinCenter.y + 0.1f }, coinRadius * 0.92f, 0.f, sf::Color(255, 214, 34));

	// Glossy white top-left specular shine & dot
	drawCenteredCircle(win, { coinCenter.x - coinRadius * 0.46f, coinCenter.y - coinRadius * 0.54f },
		coinRadius * 0.14f, sf::Color(255, 255, 245, 225), { 1.75f, 0.62f }, -38.f);
	drawCenteredCircle(win, { coinCenter.x - coinRadius * 0.66f, coinCenter.y - coinRadius * 0.28f },
		coinRadius * 0.08f, sf::Color(255, 255, 245, 210));
}


void drawSproutLeaves(sf::RenderWindow& win, sf::Vector2f edgePos, float dir, float scale, sf::Color outlineCol)
{
	const float baseDeg = (dir > 0.f) ? 0.f : 180.f;
	drawLeafLobe(win, edgePos, baseDeg - 34.f * dir, 19.f * scale, 11.f * scale, sf::Color(124, 206, 52), outlineCol);
	drawLeafLobe(win, edgePos, baseDeg + 32.f * dir, 16.f * scale, 9.5f * scale, sf::Color(102, 184, 42), outlineCol);
	drawLeafLobe(win, edgePos, baseDeg - 2.f, 21.f * scale, 12.f * scale, sf::Color(148, 224, 62), outlineCol);
}

void drawWoodenSignPlank(sf::RenderWindow& win, sf::Vector2f center, sf::Vector2f size)
{
	const sf::Vector2f tl{ center.x - size.x * 0.5f, center.y - size.y * 0.5f };

	// Sprouting lush leaf clusters around the wooden sign edges
	drawSproutLeaves(win, { tl.x + 8.f,  tl.y + 38.f }, -1.f, 1.45f, kCocoaDark);
	drawSproutLeaves(win, { tl.x + 12.f, tl.y + 84.f }, -1.f, 1.18f, kCocoaDark);
	drawSproutLeaves(win, { tl.x + size.x - 8.f,  tl.y + 36.f }, 1.f, 1.40f, kCocoaDark);
	drawSproutLeaves(win, { tl.x + size.x - 12.f, tl.y + 84.f }, 1.f, 1.25f, kCocoaDark);

	// Soft warm drop shadow behind plank
	sf::ConvexShape sh = makeRoundedShape({ size.x + 8.f, size.y + 8.f }, 26.f, 12);
	sh.setPosition({ tl.x - 4.f, tl.y + 7.f });
	sh.setFillColor(sf::Color(48, 24, 10, 74));
	win.draw(sh);

	// Thick dark chocolate wooden frame border
	const float borderW = 4.2f;
	sf::ConvexShape out = makeRoundedShape({ size.x + borderW * 2.f, size.y + borderW * 2.f }, 24.f, 12);
	out.setPosition({ tl.x - borderW, tl.y - borderW });
	out.setFillColor(kCocoaDark);
	win.draw(out);

	// Lower walnut wood depth lip
	sf::ConvexShape lip = makeRoundedShape(size, 20.f, 12);
	lip.setPosition(tl);
	lip.setFillColor(sf::Color(138, 66, 30));
	win.draw(lip);

	// Main warm honey-cedar wood face
	win.draw(makeRoundedGradient(tl, { size.x, size.y - 7.f }, 20.f,
		sf::Color(218, 138, 72), sf::Color(168, 86, 40), 12));

	// Subtle horizontal plank seam & wood grain strokes
	drawBar(win, { center.x, center.y + 12.f }, { size.x - 36.f, 3.f }, sf::Color(122, 56, 24, 110));
	drawBar(win, { center.x - 96.f, center.y - 24.f }, { 92.f, 2.5f }, sf::Color(248, 186, 116, 80));
	drawBar(win, { center.x + 110.f, center.y + 32.f }, { 82.f, 2.5f }, sf::Color(118, 52, 22, 90));
	drawBar(win, { center.x - 108.f, center.y + 34.f }, { 64.f, 2.2f }, sf::Color(118, 52, 22, 80));

	// Soft upper bevel sheen
	sf::ConvexShape gloss = makeRoundedShape({ size.x - 42.f, 7.f }, 3.5f, 6);
	gloss.setPosition({ tl.x + 21.f, tl.y + 5.f });
	gloss.setFillColor(sf::Color(255, 224, 174, 115));
	win.draw(gloss);
}

void drawPeekingCat(sf::RenderWindow& win, sf::Vector2f plankTopCenter, float timeSec, float scale)
{
	const float bob = std::sin(timeSec * 2.8f) * 2.2f * scale;
	const sf::Vector2f head{ plankTopCenter.x, plankTopCenter.y - 24.f * scale + bob };
	const sf::Color orange(246, 154, 58);
	const sf::Color orangeDark(216, 112, 34);
	const sf::Color cream(255, 248, 232);
	const sf::Color blush(255, 168, 176, 185);
	const sf::Color earPink(255, 182, 186);

	// Playful golden excitement rays upper-left
	const sf::Color rayCol(255, 214, 62);
	const float pulse = 0.85f + 0.15f * std::sin(timeSec * 4.5f);
	drawStrokeLine(win, { head.x - 74.f * scale, head.y - 46.f * scale },
		{ head.x - 94.f * scale * pulse, head.y - 66.f * scale * pulse }, 5.5f * scale, rayCol);
	drawStrokeLine(win, { head.x - 84.f * scale, head.y - 26.f * scale },
		{ head.x - 108.f * scale * pulse, head.y - 36.f * scale * pulse }, 5.f * scale, rayCol);
	drawStrokeLine(win, { head.x - 62.f * scale, head.y - 54.f * scale },
		{ head.x - 68.f * scale * pulse, head.y - 76.f * scale * pulse }, 4.5f * scale, rayCol);

	// Curvy wagging tail rising up on the right side
	const float wag = std::sin(timeSec * 3.4f) * 6.f * scale;
	const sf::Vector2f t1{ head.x + 76.f * scale, plankTopCenter.y - 6.f * scale };
	const sf::Vector2f t2{ head.x + 92.f * scale + wag * 0.6f, plankTopCenter.y - 32.f * scale };
	const sf::Vector2f t3{ head.x + 86.f * scale + wag, plankTopCenter.y - 56.f * scale };
	drawStrokeLine(win, t1, t2, 22.f * scale, kCocoaDark);
	drawStrokeLine(win, t2, t3, 22.f * scale, kCocoaDark);
	drawCenteredCircle(win, t3, 14.5f * scale, kCocoaDark);
	drawStrokeLine(win, t1, t2, 16.f * scale, orange);
	drawStrokeLine(win, t2, t3, 16.f * scale, orange);
	drawCenteredCircle(win, t3, 11.5f * scale, cream);

	// Pointy cat ears (left & right)
	auto drawEar = [&](float dir) {
		sf::ConvexShape outEar(3);
		outEar.setPoint(0, { head.x + dir * 16.f * scale, head.y - 24.f * scale });
		outEar.setPoint(1, { head.x + dir * 48.f * scale, head.y - 62.f * scale });
		outEar.setPoint(2, { head.x + dir * 50.f * scale, head.y - 6.f * scale });
		outEar.setFillColor(orange);
		outEar.setOutlineColor(kCocoaDark);
		outEar.setOutlineThickness(3.6f * scale);
		win.draw(outEar);

		sf::ConvexShape inEar(3);
		inEar.setPoint(0, { head.x + dir * 24.f * scale, head.y - 24.f * scale });
		inEar.setPoint(1, { head.x + dir * 42.f * scale, head.y - 48.f * scale });
		inEar.setPoint(2, { head.x + dir * 43.f * scale, head.y - 16.f * scale });
		inEar.setFillColor(earPink);
		win.draw(inEar);
		};
	drawEar(-1.f);
	drawEar(1.f);

	// Rounded head outline + cream face
	drawCenteredCircle(win, head, 52.f * scale, kCocoaDark, { 1.12f, 0.86f });
	drawCenteredCircle(win, head, 48.f * scale, cream, { 1.11f, 0.85f });

	// Orange ginger forehead patches (classic calico/tabby cap!)
	drawCenteredCircle(win, { head.x - 24.f * scale, head.y - 18.f * scale }, 26.f * scale, orange, { 1.05f, 0.78f }, -20.f);
	drawCenteredCircle(win, { head.x + 24.f * scale, head.y - 18.f * scale }, 26.f * scale, orange, { 1.05f, 0.78f }, 20.f);
	// Cream inverted triangle notch on forehead
	sf::ConvexShape notch(3);
	notch.setPoint(0, { head.x - 24.f * scale, head.y - 6.f * scale });
	notch.setPoint(1, { head.x,                 head.y - 30.f * scale });
	notch.setPoint(2, { head.x + 24.f * scale, head.y - 6.f * scale });
	notch.setFillColor(cream);
	win.draw(notch);
	// Three tiny tabby forehead stripes
	drawBar(win, { head.x,                head.y - 34.f * scale }, { 6.f * scale, 12.f * scale }, orangeDark);
	drawBar(win, { head.x - 12.f * scale, head.y - 32.f * scale }, { 5.f * scale, 9.f * scale }, orangeDark, -18.f);
	drawBar(win, { head.x + 12.f * scale, head.y - 32.f * scale }, { 5.f * scale, 9.f * scale }, orangeDark, 18.f);

	// Happy smiling closed ^ ^ eyes
	drawThickArc(win, { head.x - 21.f * scale, head.y - 1.f * scale }, 6.f * scale, 10.f * scale, 200.f, 340.f, 12, kCocoaDark);
	drawThickArc(win, { head.x + 21.f * scale, head.y - 1.f * scale }, 6.f * scale, 10.f * scale, 200.f, 340.f, 12, kCocoaDark);

	// Rosy pink blush cheeks
	drawCenteredCircle(win, { head.x - 31.f * scale, head.y + 8.f * scale }, 8.5f * scale, blush, { 1.35f, 0.70f });
	drawCenteredCircle(win, { head.x + 31.f * scale, head.y + 8.f * scale }, 8.5f * scale, blush, { 1.35f, 0.70f });

	// Tiny triangle nose + cute happy cat 'w' mouth
	sf::ConvexShape nose(3);
	nose.setPoint(0, { head.x - 4.8f * scale, head.y + 2.f * scale });
	nose.setPoint(1, { head.x + 4.8f * scale, head.y + 2.f * scale });
	nose.setPoint(2, { head.x,                head.y + 7.2f * scale });
	nose.setFillColor(sf::Color(224, 96, 108));
	win.draw(nose);

	drawThickArc(win, { head.x - 5.2f * scale, head.y + 9.5f * scale }, 3.2f * scale, 6.f * scale, 10.f, 175.f, 10, kCocoaDark);
	drawThickArc(win, { head.x + 5.2f * scale, head.y + 9.5f * scale }, 3.2f * scale, 6.f * scale, 5.f, 170.f, 10, kCocoaDark);

	// Tiny side whisker ticks
	drawStrokeLine(win, { head.x - 42.f * scale, head.y + 3.f * scale }, { head.x - 56.f * scale, head.y + 1.f * scale }, 2.2f * scale, kCocoaDark);
	drawStrokeLine(win, { head.x - 42.f * scale, head.y + 9.f * scale }, { head.x - 55.f * scale, head.y + 11.f * scale }, 2.2f * scale, kCocoaDark);
	drawStrokeLine(win, { head.x + 42.f * scale, head.y + 3.f * scale }, { head.x + 56.f * scale, head.y + 1.f * scale }, 2.2f * scale, kCocoaDark);
	drawStrokeLine(win, { head.x + 42.f * scale, head.y + 9.f * scale }, { head.x + 55.f * scale, head.y + 11.f * scale }, 2.2f * scale, kCocoaDark);

	// Two plump cream paws gripping the top plank edge
	auto drawGripPaw = [&](float px) {
		const sf::Vector2f pc{ px, plankTopCenter.y + 3.f * scale };
		drawCenteredCircle(win, pc, 18.f * scale, kCocoaDark, { 1.18f, 0.85f });
		drawCenteredCircle(win, pc, 14.5f * scale, cream, { 1.15f, 0.82f });
		drawStrokeLine(win, { pc.x - 6.f * scale, pc.y + 4.f * scale }, { pc.x - 6.f * scale, pc.y + 11.f * scale }, 2.2f * scale, kCocoa);
		drawStrokeLine(win, { pc.x + 6.f * scale, pc.y + 4.f * scale }, { pc.x + 6.f * scale, pc.y + 11.f * scale }, 2.2f * scale, kCocoa);
		};
	drawGripPaw(plankTopCenter.x - 40.f * scale);
	drawGripPaw(plankTopCenter.x + 40.f * scale);
}

// ============================================================================
// BUTTON CLASS (WoodLeafPill, RoundCream, JellyPill, JellySquircle)
// ============================================================================
Button::Button(const sf::Font& font, const std::string& label,
	sf::Vector2f position, sf::Vector2f size, unsigned int charSize)
	: m_text(font, label, charSize)
	, m_subtext(font, "", 13u)
	, m_basePosition(position)
	, m_size(size)
	, m_phaseOffset(position.y * 0.015f + position.x * 0.005f)
{
	m_text.setStyle(sf::Text::Bold);
	m_subtext.setStyle(sf::Text::Bold);
	setTheme(ButtonTheme::Green);
}

void Button::setText(const std::string& label) { m_text.setString(label); }
void Button::setSubtext(const std::string& sub) { m_subtext.setString(sub); }
void Button::setStyle(ButtonStyle style) { m_style = style; }
void Button::setIcon(ButtonIcon icon) { m_icon = icon; }
void Button::setActive(bool active) { m_isActive = active; }

void Button::setTheme(ButtonTheme theme)
{
	m_theme = theme;
	switch (theme)
	{
	case ButtonTheme::Cream:
		m_outlineCol = sf::Color(112, 52, 22);
		m_lipCol = sf::Color(228, 192, 160);
		m_topCol = sf::Color(255, 250, 238);
		m_botCol = sf::Color(246, 226, 198);
		m_textCol = sf::Color(92, 42, 18);
		m_textOutlineCol = sf::Color::Transparent;
		m_textOutlined = false;
		m_iconOutlined = false;
		break;
	case ButtonTheme::AmberPlay:
		m_outlineCol = sf::Color(108, 48, 18);
		m_lipCol = sf::Color(208, 114, 14);
		m_topCol = sf::Color(255, 218, 86);
		m_botCol = sf::Color(246, 148, 22);
		m_textCol = sf::Color(86, 38, 14);
		m_textOutlineCol = sf::Color::Transparent;
		m_textOutlined = false;
		m_iconOutlined = true; // Crisp white play triangle outlined in dark brown!
		break;
	case ButtonTheme::Pink:
		m_outlineCol = sf::Color(124, 18, 48);
		m_lipCol = sf::Color(204, 34, 82);
		m_topCol = sf::Color(255, 118, 158);
		m_botCol = sf::Color(240, 56, 108);
		m_textCol = sf::Color(255, 255, 255);
		m_textOutlineCol = sf::Color(148, 22, 58);
		m_textOutlined = true;
		m_iconOutlined = true;
		break;
	case ButtonTheme::Green:
		m_outlineCol = sf::Color(24, 92, 12);
		m_lipCol = sf::Color(48, 148, 18);
		m_topCol = sf::Color(118, 232, 54);
		m_botCol = sf::Color(62, 184, 24);
		m_textCol = sf::Color(255, 255, 255);
		m_textOutlineCol = sf::Color(32, 114, 16);
		m_textOutlined = true;
		m_iconOutlined = true;
		break;
	case ButtonTheme::Gold:
		m_outlineCol = sf::Color(134, 62, 10);
		m_lipCol = sf::Color(208, 118, 14);
		m_topCol = sf::Color(255, 222, 82);
		m_botCol = sf::Color(244, 152, 20);
		m_textCol = sf::Color(255, 255, 255);
		m_textOutlineCol = sf::Color(156, 74, 12);
		m_textOutlined = true;
		m_iconOutlined = true;
		break;
	case ButtonTheme::Sky:
		m_outlineCol = sf::Color(22, 74, 134);
		m_lipCol = sf::Color(36, 118, 194);
		m_topCol = sf::Color(112, 208, 255);
		m_botCol = sf::Color(48, 154, 232);
		m_textCol = sf::Color(255, 255, 255);
		m_textOutlineCol = sf::Color(26, 86, 152);
		m_textOutlined = true;
		m_iconOutlined = true;
		break;
	case ButtonTheme::Purple:
		m_outlineCol = sf::Color(72, 20, 122);
		m_lipCol = sf::Color(118, 42, 196);
		m_topCol = sf::Color(202, 122, 255);
		m_botCol = sf::Color(148, 66, 238);
		m_textCol = sf::Color(255, 255, 255);
		m_textOutlineCol = sf::Color(86, 26, 142);
		m_textOutlined = true;
		m_iconOutlined = true;
		break;
	case ButtonTheme::CreamInactive:
		m_outlineCol = sf::Color(142, 86, 52);
		m_lipCol = sf::Color(228, 198, 170);
		m_topCol = sf::Color(255, 248, 236);
		m_botCol = sf::Color(242, 224, 200);
		m_textCol = sf::Color(126, 68, 36);
		m_textOutlineCol = sf::Color::Transparent;
		m_textOutlined = false;
		m_iconOutlined = false;
		break;
	}
}

void Button::update(float dt, bool mouseDown)
{
	m_animTime += dt;
	const float hoverTarget = m_isHovered ? 1.f : 0.f;
	const float pressTarget = (m_isHovered && mouseDown) ? 1.f : 0.f;
	m_hoverT += (hoverTarget - m_hoverT) * std::min(1.f, dt * 16.f);
	m_pressT += (pressTarget - m_pressT) * std::min(1.f, dt * 24.f);
}

sf::FloatRect Button::getHitRect() const
{
	return sf::FloatRect(
		{ m_basePosition.x - m_size.x * 0.5f, m_basePosition.y - m_size.y * 0.5f },
		m_size
	);
}

bool Button::updateHover(sf::Vector2f mousePos)
{
	const bool wasHovered = m_isHovered;
	m_isHovered = getHitRect().contains(mousePos);
	return (!wasHovered && m_isHovered);
}

bool Button::isClicked(sf::Vector2f mousePos) const
{
	return getHitRect().contains(mousePos);
}

void Button::draw(sf::RenderWindow& win) const
{
	const float scale = 1.f + 0.042f * m_hoverT - 0.06f * m_pressT;
	const float nudgeY = -2.2f * m_hoverT + 2.4f * m_pressT;
	const sf::Vector2f sz{ m_size.x * scale, m_size.y * scale };
	const sf::Vector2f center{ m_basePosition.x, m_basePosition.y + nudgeY };
	const sf::Vector2f tl{ center.x - sz.x * 0.5f, center.y - sz.y * 0.5f };

	// Gentle theme-locked breathing color shimmer + lift on hover
	const float shimmerWave = std::sin(m_animTime * 2.2f + m_phaseOffset);
	const float hueShift = shimmerWave * 3.8f + m_hoverT * 6.5f;
	const float bright = 1.0f + 0.08f * m_hoverT + (m_isActive ? 0.04f : 0.f);
	const float satBoost = 1.0f + 0.06f * m_hoverT;

	const sf::Color topCur = (m_theme == ButtonTheme::Cream || m_theme == ButtonTheme::CreamInactive)
		? lerpColor(m_topCol, sf::Color(255, 255, 248), 0.35f * m_hoverT)
		: shiftHue(m_topCol, hueShift, satBoost, bright);
	const sf::Color botCur = (m_theme == ButtonTheme::Cream || m_theme == ButtonTheme::CreamInactive)
		? lerpColor(m_botCol, sf::Color(255, 244, 224), 0.35f * m_hoverT)
		: shiftHue(m_botCol, hueShift, satBoost, bright);
	const sf::Color lipCur = (m_theme == ButtonTheme::Cream || m_theme == ButtonTheme::CreamInactive)
		? m_lipCol
		: shiftHue(m_lipCol, hueShift * 0.7f, 1.f, 1.f + 0.04f * m_hoverT);

	// ------------------------------------------------------------------------
	// STYLE A: Top-Right Circular Cream Sound Toggle (matches main menu image)
	// ------------------------------------------------------------------------
	if (m_style == ButtonStyle::RoundCream)
	{
		const float r = std::min(sz.x, sz.y) * 0.5f;
		// Optional cute golden shimmer ticks upper-left when active
		if (m_showShimmer) {
			const float p = 0.85f + 0.15f * std::sin(m_animTime * 4.f);
			drawStrokeLine(win, { center.x - r * 1.15f, center.y - r * 0.72f },
				{ center.x - r * 1.48f * p, center.y - r * 0.96f * p }, 4.2f * scale, sf::Color(255, 224, 92));
			drawStrokeLine(win, { center.x - r * 1.24f, center.y - r * 0.38f },
				{ center.x - r * 1.56f * p, center.y - r * 0.48f * p }, 3.8f * scale, sf::Color(255, 224, 92));
		}

		drawCenteredCircle(win, { center.x, center.y + 4.f * scale }, r + 3.2f * scale, sf::Color(62, 28, 12, 68));
		drawCenteredCircle(win, center, r + 3.2f * scale, m_outlineCol);
		drawCenteredCircle(win, center, r, lipCur);
		drawCenteredCircle(win, { center.x, center.y - 2.6f * scale }, r - 1.5f * scale, topCur);
		drawCenteredCircle(win, { center.x, center.y + 1.8f * scale }, r - 3.0f * scale, botCur);
		drawCenteredCircle(win, { center.x, center.y - 1.0f * scale }, r - 4.0f * scale, lerpColor(topCur, botCur, 0.35f));
		// Glossy upper crescent highlight
		drawCenteredCircle(win, { center.x - r * 0.22f, center.y - r * 0.46f }, r * 0.32f,
			sf::Color(255, 255, 255, 130), { 1.45f, 0.52f }, -22.f);

		drawIcon(win, center, r * 0.92f, m_textCol, m_outlineCol, 0.f, false);
		return;
	}

	// ------------------------------------------------------------------------
	// STYLE B: Main Menu Wood/Leaf Pill Stack (Play / Leaderboard / Settings / Exit)
	// ------------------------------------------------------------------------
	if (m_style == ButtonStyle::WoodLeafPill)
	{
		const float rad = sz.y * 0.5f;
		const float borderW = 3.0f * scale;

		// Lush sprouting leaf tufts behind both edges!
		if (m_showLeaves) {
			drawSproutLeaves(win, { tl.x + 8.f * scale, center.y }, -1.f, scale * 0.88f, m_outlineCol);
			drawSproutLeaves(win, { tl.x + sz.x - 8.f * scale, center.y }, 1.f, scale * 0.88f, m_outlineCol);
		}

		// Drop shadow
		sf::ConvexShape sh = makeRoundedShape({ sz.x + borderW * 2.f, sz.y + borderW * 2.f }, rad + borderW, 12);
		sh.setPosition({ tl.x - borderW, tl.y - borderW + 4.5f * scale });
		sh.setFillColor(sf::Color(52, 24, 10, 72));
		win.draw(sh);

		// Thick brown outer rim
		sf::ConvexShape border = makeRoundedShape({ sz.x + borderW * 2.f, sz.y + borderW * 2.f }, rad + borderW, 12);
		border.setPosition({ tl.x - borderW, tl.y - borderW });
		border.setFillColor(m_outlineCol);
		win.draw(border);

		// Recessed lower bevel lip
		sf::ConvexShape lip = makeRoundedShape(sz, rad, 12);
		lip.setPosition(tl);
		lip.setFillColor(lipCur);
		win.draw(lip);

		// Glossy convex face
		const float lipDrop = 3.6f * scale * (1.f - 0.5f * m_pressT);
		win.draw(makeRoundedGradient(tl, { sz.x, std::max(10.f, sz.y - lipDrop) }, rad, topCur, botCur, 12));

		// Soft white glossy top band sheen
		sf::ConvexShape gloss = makeRoundedShape({ sz.x - rad * 1.15f, sz.y * 0.28f }, sz.y * 0.14f, 8);
		gloss.setPosition({ tl.x + rad * 0.58f, tl.y + 3.5f * scale });
		gloss.setFillColor(sf::Color(255, 255, 255, m_theme == ButtonTheme::AmberPlay ? 125 : 155));
		win.draw(gloss);

		// Cute subtle faded paw accents on the right curve (exact touch from main menu image!)
		const sf::Color speckCol = (m_theme == ButtonTheme::AmberPlay)
			? sf::Color(198, 108, 18, 86) : sf::Color(208, 168, 134, 92);
		drawPawPrint(win, { tl.x + sz.x - 28.f * scale, center.y - 2.f * scale }, 13.f * scale, 22.f, speckCol);

		// Balanced icon + text
		const bool hasIcon = (m_icon != ButtonIcon::None);
		const float iconSz = hasIcon ? (sz.y * 0.50f) : 0.f;
		sf::Text txt = m_text;
		txt.setScale({ scale, scale });
		const sf::FloatRect tb = txt.getLocalBounds();
		const float textW = tb.size.x * scale;
		const float gap = hasIcon ? (14.f * scale) : 0.f;
		const float startX = center.x - (iconSz + gap + textW) * 0.5f - 4.f * scale;
		const float faceY = center.y - lipDrop * 0.42f;

		if (hasIcon) {
			const sf::Color iconFill = (m_theme == ButtonTheme::AmberPlay) ? sf::Color::White : m_textCol;
			drawIcon(win, { startX + iconSz * 0.5f, faceY }, iconSz, iconFill, m_outlineCol, 2.5f * scale, m_iconOutlined);
		}
		txt.setOrigin({ tb.position.x + tb.size.x * 0.5f, tb.position.y + tb.size.y * 0.5f });
		txt.setFillColor(m_textCol);
		txt.setPosition({ startX + iconSz + gap + textW * 0.5f, faceY - 0.5f * scale });
		win.draw(txt);
		return;
	}

	// ------------------------------------------------------------------------
	// STYLE C & D: Glossy Candy Jelly Pill / Squircle (Home, Restart, Pause, Jump, Slide)
	// ------------------------------------------------------------------------
	const bool isSquircle = (m_style == ButtonStyle::JellySquircle);
	const float borderW = (isSquircle ? 3.8f : 3.2f) * scale;
	const float lipDrop = (isSquircle ? 4.2f : 3.6f) * scale * (1.f - 0.5f * m_pressT);
	const float power = isSquircle
		? ((sz.x / std::max(1.f, sz.y) > 1.25f) ? 2.6f : 3.6f) // wide plump oval (Jump/Slide) vs rounded square (Pause)
		: 3.4f;

	std::vector<sf::Vector2f> pts;

	if (isSquircle) {
		const float hw = sz.x * 0.5f, hh = sz.y * 0.5f;
		appendSuperellipsePoints(pts, { center.x, center.y + 4.5f * scale }, hw + borderW, hh + borderW, power);
		drawFlatPolygon(win, pts, { center.x, center.y + 4.5f * scale }, sf::Color(48, 22, 18, 72));

		appendSuperellipsePoints(pts, center, hw + borderW, hh + borderW, power);
		drawFlatPolygon(win, pts, center, m_outlineCol);

		appendSuperellipsePoints(pts, center, hw, hh, power);
		drawFlatPolygon(win, pts, center, lipCur);

		const sf::Vector2f faceC{ center.x, center.y - lipDrop * 0.45f };
		const float fhh = std::max(8.f, hh - lipDrop * 0.55f);
		appendSuperellipsePoints(pts, faceC, hw - 1.5f * scale, fhh, power);
		drawVertGradPolygon(win, pts, faceC, faceC.y - fhh, faceC.y + fhh, topCur, botCur);

		// Glossy upper curved shine band
		const sf::Vector2f shineC{ faceC.x, faceC.y - fhh * 0.48f };
		appendSuperellipsePoints(pts, shineC, hw * 0.72f, fhh * 0.36f, 2.5f, 32);
		drawFlatPolygon(win, pts, shineC, sf::Color(255, 255, 255, 92));

		// Signature bright white specular jelly dot/pill on top-left
		drawCenteredCircle(win, { faceC.x - hw * 0.50f, faceC.y - fhh * 0.48f },
			std::min(hw, fhh) * 0.14f, sf::Color(255, 255, 255, 235), { 1.85f, 0.72f }, -32.f);
	}
	else {
		const float rad = sz.y * 0.48f;
		sf::ConvexShape sh = makeRoundedShape({ sz.x + borderW * 2.f, sz.y + borderW * 2.f }, rad + borderW, 12);
		sh.setPosition({ tl.x - borderW, tl.y - borderW + 4.f * scale });
		sh.setFillColor(sf::Color(54, 24, 14, 70));
		win.draw(sh);

		sf::ConvexShape border = makeRoundedShape({ sz.x + borderW * 2.f, sz.y + borderW * 2.f }, rad + borderW, 12);
		border.setPosition({ tl.x - borderW, tl.y - borderW });
		border.setFillColor(m_outlineCol);
		win.draw(border);

		sf::ConvexShape lip = makeRoundedShape(sz, rad, 12);
		lip.setPosition(tl);
		lip.setFillColor(lipCur);
		win.draw(lip);

		const float faceH = std::max(10.f, sz.y - lipDrop);
		win.draw(makeRoundedGradient(tl, { sz.x, faceH }, rad, topCur, botCur, 12));

		// Glossy candy top sheen band
		const float glossW = std::max(16.f, sz.x - rad * 1.1f);
		sf::ConvexShape gloss = makeRoundedShape({ glossW, faceH * 0.34f }, faceH * 0.17f, 8);
		gloss.setPosition({ tl.x + (sz.x - glossW) * 0.5f, tl.y + 3.2f * scale });
		gloss.setFillColor(sf::Color(255, 255, 255, m_theme == ButtonTheme::CreamInactive ? 145 : 98));
		win.draw(gloss);

		// Small specular white pill on upper-left shoulder
		drawCenteredCircle(win, { tl.x + rad * 0.65f, tl.y + faceH * 0.22f },
			std::max(2.6f, sz.y * 0.068f), sf::Color(255, 255, 255, 225), { 2.0f, 0.72f }, -26.f);
	}

	// Content layout (stacked for Jump/Slide squircles; horizontal for JellyPills)
	const bool hasText = !m_text.getString().isEmpty();
	const bool hasSub = !m_subtext.getString().isEmpty();
	const bool hasIcon = (m_icon != ButtonIcon::None);
	const sf::Vector2f faceC{ center.x, center.y - lipDrop * 0.42f };

	sf::Text txt = m_text;
	if (m_textOutlined) {
		txt.setOutlineColor(m_textOutlineCol);
		txt.setOutlineThickness(2.6f);
	}
	txt.setFillColor(m_textCol);
	txt.setScale({ scale, scale });
	const sf::FloatRect tb = txt.getLocalBounds();

	// Stacked Icon + Label inside wide Squircle (Jump / Slide!)
	if (isSquircle && hasIcon && hasText) {
		drawIcon(win, { faceC.x, faceC.y - sz.y * 0.17f }, sz.y * 0.42f, m_textCol, m_textOutlineCol, 2.8f * scale, m_iconOutlined);
		txt.setOrigin({ tb.position.x + tb.size.x * 0.5f, tb.position.y + tb.size.y * 0.5f });
		txt.setPosition({ faceC.x, faceC.y + sz.y * 0.22f });
		win.draw(txt);
		return;
	}

	// Icon-only button (Pause, -, +)
	if (!hasText && hasIcon) {
		const float iSz = sz.y * (isSquircle ? 0.56f : 0.48f);
		drawIcon(win, faceC, iSz, m_textCol, m_textOutlineCol, 2.6f * scale, m_iconOutlined);
		return;
	}

	// Label + right-aligned subtitle (Level Select Easy / Medium / Hard)
	if (hasSub) {
		const float iconSz = hasIcon ? (sz.y * 0.48f) : 0.f;
		const float contentX = tl.x + 24.f * scale;
		if (hasIcon)
			drawIcon(win, { contentX + iconSz * 0.5f, faceC.y }, iconSz, m_textCol, m_textOutlineCol, 2.4f * scale, m_iconOutlined);

		txt.setOrigin({ tb.position.x, tb.position.y + tb.size.y * 0.5f });
		txt.setPosition({ contentX + (hasIcon ? iconSz + 12.f * scale : 0.f), faceC.y - 0.5f });
		win.draw(txt);

		sf::Text sub = m_subtext;
		sub.setScale({ scale, scale });
		sub.setFillColor(sf::Color(255, 252, 240, 238));
		const sf::FloatRect sb = sub.getLocalBounds();
		sub.setOrigin({ sb.position.x + sb.size.x, sb.position.y + sb.size.y * 0.5f });
		sub.setPosition({ tl.x + sz.x - 24.f * scale, faceC.y });
		win.draw(sub);
		return;
	}

	// Centered icon + text (Home, Restart, Resume, Back, Leaderboard)
	const float iconSz = hasIcon ? (sz.y * 0.50f) : 0.f;
	const float gap = (hasIcon && hasText) ? (11.f * scale) : 0.f;
	const float textW = tb.size.x * scale;
	const float startX = faceC.x - (iconSz + gap + textW) * 0.5f;

	if (hasIcon)
		drawIcon(win, { startX + iconSz * 0.5f, faceC.y }, iconSz, m_textCol, m_textOutlineCol, 2.6f * scale, m_iconOutlined);

	txt.setOrigin({ tb.position.x + tb.size.x * 0.5f, tb.position.y + tb.size.y * 0.5f });
	txt.setPosition({ startX + iconSz + gap + textW * 0.5f, faceC.y - 0.6f });
	win.draw(txt);
}

// ============================================================================
// CRISP VECTOR ICONS (With Optional Thick Cartoon Outline)
// ============================================================================
void Button::drawIcon(sf::RenderWindow& win, sf::Vector2f c, float s,
	sf::Color fillCol, sf::Color outlineCol, float outlineThick, bool useOutline) const
{
	const float t = std::max(2.0f, s * 0.14f);

	auto drawPass = [&](sf::Color col, float extraW) {
		const float st = t + extraW * 2.f;

		switch (m_icon)
		{
		case ButtonIcon::Play: {
			sf::ConvexShape tri(3);
			tri.setPoint(0, { -s * 0.30f, -s * 0.42f });
			tri.setPoint(1, { s * 0.44f,  0.f });
			tri.setPoint(2, { -s * 0.30f,  s * 0.42f });
			tri.setPosition(c);
			tri.setFillColor(col);
			if (useOutline && extraW == 0.f) {
				tri.setOutlineColor(outlineCol);
				tri.setOutlineThickness(outlineThick);
			}
			win.draw(tri);
			break;
		}
		case ButtonIcon::Home: {
			sf::ConvexShape roof(3);
			roof.setPoint(0, { -s * 0.52f, -s * 0.02f });
			roof.setPoint(1, { 0.f,       -s * 0.46f });
			roof.setPoint(2, { s * 0.52f, -s * 0.02f });
			roof.setPosition(c);
			roof.setFillColor(col);
			if (extraW > 0.f) { roof.setOutlineColor(col); roof.setOutlineThickness(extraW); }
			win.draw(roof);

			drawBar(win, { c.x, c.y + s * 0.20f }, { s * 0.72f + extraW * 2.f, s * 0.48f + extraW * 2.f }, col);
			if (extraW == 0.f && useOutline)
				drawBar(win, { c.x, c.y + s * 0.29f }, { s * 0.20f, s * 0.30f }, outlineCol);
			else if (extraW == 0.f)
				drawBar(win, { c.x, c.y + s * 0.29f }, { s * 0.20f, s * 0.30f }, m_topCol);
			break;
		}
		case ButtonIcon::Restart: {
			const float inner = s * 0.23f - extraW, outer = s * 0.44f + extraW, mid = (s * 0.23f + s * 0.44f) * 0.5f;
			drawThickArc(win, c, std::max(0.5f, inner), outer, 40.f, 322.f, 24, col);
			const float rad = 322.f * (kPi / 180.f);
			const sf::Vector2f radial{ std::cos(rad), std::sin(rad) };
			const sf::Vector2f tangent{ -radial.y, radial.x };
			sf::ConvexShape head(3);
			head.setPoint(0, c + radial * mid + tangent * (s * 0.30f + extraW));
			head.setPoint(1, c + radial * (mid + s * 0.24f + extraW) - tangent * (s * 0.04f));
			head.setPoint(2, c + radial * (mid - s * 0.24f - extraW) - tangent * (s * 0.04f));
			head.setFillColor(col);
			win.draw(head);
			break;
		}
		case ButtonIcon::Pause: {
			drawBar(win, { c.x - s * 0.22f, c.y }, { s * 0.26f + extraW * 2.f, s * 0.78f + extraW * 2.f }, col);
			drawBar(win, { c.x + s * 0.22f, c.y }, { s * 0.26f + extraW * 2.f, s * 0.78f + extraW * 2.f }, col);
			break;
		}
		case ButtonIcon::ArrowUp: {
			sf::ConvexShape head(3);
			head.setPoint(0, { -s * 0.46f,  s * 0.02f });
			head.setPoint(1, { 0.f,       -s * 0.46f });
			head.setPoint(2, { s * 0.46f,  s * 0.02f });
			head.setPosition(c);
			head.setFillColor(col);
			if (extraW > 0.f) { head.setOutlineColor(col); head.setOutlineThickness(extraW); }
			win.draw(head);
			drawBar(win, { c.x, c.y + s * 0.20f }, { s * 0.36f + extraW * 2.f, s * 0.48f + extraW * 2.f }, col);
			break;
		}
		case ButtonIcon::ArrowDown: {
			sf::ConvexShape head(3);
			head.setPoint(0, { -s * 0.46f, -s * 0.02f });
			head.setPoint(1, { 0.f,        s * 0.46f });
			head.setPoint(2, { s * 0.46f, -s * 0.02f });
			head.setPosition(c);
			head.setFillColor(col);
			if (extraW > 0.f) { head.setOutlineColor(col); head.setOutlineThickness(extraW); }
			win.draw(head);
			drawBar(win, { c.x, c.y - s * 0.20f }, { s * 0.36f + extraW * 2.f, s * 0.48f + extraW * 2.f }, col);
			break;
		}
		case ButtonIcon::Trophy: {
			sf::ConvexShape cup(6);
			cup.setPoint(0, { -s * 0.34f, -s * 0.40f });
			cup.setPoint(1, { s * 0.34f, -s * 0.40f });
			cup.setPoint(2, { s * 0.26f, -s * 0.02f });
			cup.setPoint(3, { s * 0.08f,  s * 0.14f });
			cup.setPoint(4, { -s * 0.08f,  s * 0.14f });
			cup.setPoint(5, { -s * 0.26f, -s * 0.02f });
			cup.setPosition(c);
			cup.setFillColor(col);
			if (extraW > 0.f) { cup.setOutlineColor(col); cup.setOutlineThickness(extraW); }
			win.draw(cup);
			drawThickArc(win, { c.x - s * 0.28f, c.y - s * 0.20f }, std::max(0.5f, s * 0.10f - extraW), s * 0.18f + extraW, 90.f, 270.f, 10, col);
			drawThickArc(win, { c.x + s * 0.28f, c.y - s * 0.20f }, std::max(0.5f, s * 0.10f - extraW), s * 0.18f + extraW, -90.f, 90.f, 10, col);
			drawBar(win, { c.x, c.y + s * 0.25f }, { s * 0.12f + extraW * 2.f, s * 0.24f + extraW * 2.f }, col);
			drawBar(win, { c.x, c.y + s * 0.39f }, { s * 0.44f + extraW * 2.f, s * 0.12f + extraW * 2.f }, col);
			break;
		}
		case ButtonIcon::Gear: {
			for (int i = 0; i < 8; ++i)
				drawBar(win, c, { s * 0.21f + extraW * 2.f, s * 0.90f + extraW * 2.f }, col, i * 45.f);
			drawCenteredCircle(win, c, s * 0.34f + extraW, col);
			if (extraW == 0.f)
				drawCenteredCircle(win, c, s * 0.15f, useOutline ? outlineCol : m_topCol);
			break;
		}
		case ButtonIcon::Exit: {
			drawStrokeLine(win, { c.x - s * 0.34f, c.y - s * 0.38f }, { c.x + s * 0.02f, c.y - s * 0.38f }, st, col);
			drawStrokeLine(win, { c.x - s * 0.34f, c.y - s * 0.38f }, { c.x - s * 0.34f, c.y + s * 0.38f }, st, col);
			drawStrokeLine(win, { c.x - s * 0.34f, c.y + s * 0.38f }, { c.x + s * 0.02f, c.y + s * 0.38f }, st, col);
			drawStrokeLine(win, { c.x - s * 0.08f, c.y }, { c.x + s * 0.36f, c.y }, st, col);
			drawStrokeLine(win, { c.x + s * 0.16f, c.y - s * 0.19f }, { c.x + s * 0.38f, c.y }, st, col);
			drawStrokeLine(win, { c.x + s * 0.16f, c.y + s * 0.19f }, { c.x + s * 0.38f, c.y }, st, col);
			break;
		}
		case ButtonIcon::Back: {
			drawStrokeLine(win, { c.x + s * 0.36f, c.y }, { c.x - s * 0.28f, c.y }, st * 1.05f, col);
			drawStrokeLine(win, { c.x - s * 0.04f, c.y - s * 0.26f }, { c.x - s * 0.32f, c.y }, st * 1.05f, col);
			drawStrokeLine(win, { c.x - s * 0.04f, c.y + s * 0.26f }, { c.x - s * 0.32f, c.y }, st * 1.05f, col);
			break;
		}
		case ButtonIcon::Music: {
			drawBar(win, { c.x - s * 0.12f, c.y - s * 0.06f }, { s * 0.11f + extraW * 2.f, s * 0.56f + extraW * 2.f }, col);
			drawBar(win, { c.x + s * 0.24f, c.y - s * 0.14f }, { s * 0.11f + extraW * 2.f, s * 0.56f + extraW * 2.f }, col);
			drawBar(win, { c.x + s * 0.06f, c.y - s * 0.32f }, { s * 0.44f + extraW * 2.f, s * 0.14f + extraW * 2.f }, col, -12.f);
			drawCenteredCircle(win, { c.x - s * 0.21f, c.y + s * 0.23f }, s * 0.135f + extraW, col, { 1.25f, 0.85f });
			drawCenteredCircle(win, { c.x + s * 0.15f, c.y + s * 0.15f }, s * 0.135f + extraW, col, { 1.25f, 0.85f });
			break;
		}
		case ButtonIcon::Sound:
		case ButtonIcon::SoundOff: {
			sf::ConvexShape spk(4);
			spk.setPoint(0, { -s * 0.36f, -s * 0.16f });
			spk.setPoint(1, { -s * 0.14f, -s * 0.16f });
			spk.setPoint(2, { s * 0.10f, -s * 0.38f });
			spk.setPoint(3, { s * 0.10f,  s * 0.38f });
			spk.setPosition(c);
			spk.setFillColor(col);
			if (extraW > 0.f) { spk.setOutlineColor(col); spk.setOutlineThickness(extraW); }
			win.draw(spk);
			drawBar(win, { c.x - s * 0.22f, c.y }, { s * 0.26f + extraW * 2.f, s * 0.32f + extraW * 2.f }, col);
			if (m_icon == ButtonIcon::Sound) {
				drawThickArc(win, { c.x + s * 0.06f, c.y }, std::max(0.5f, s * 0.16f - extraW), s * 0.24f + extraW, -45.f, 45.f, 10, col);
				drawThickArc(win, { c.x + s * 0.06f, c.y }, std::max(0.5f, s * 0.31f - extraW), s * 0.39f + extraW, -45.f, 45.f, 10, col);
			}
			else {
				drawStrokeLine(win, { c.x + s * 0.18f, c.y - s * 0.20f }, { c.x + s * 0.44f, c.y + s * 0.18f }, st, col);
				drawStrokeLine(win, { c.x + s * 0.44f, c.y - s * 0.20f }, { c.x + s * 0.18f, c.y + s * 0.18f }, st, col);
			}
			break;
		}
		case ButtonIcon::Plus:
			drawBar(win, c, { s * 0.62f + extraW * 2.f, st }, col);
			drawBar(win, c, { st, s * 0.62f + extraW * 2.f }, col);
			break;
		case ButtonIcon::Minus:
			drawBar(win, c, { s * 0.62f + extraW * 2.f, st }, col);
			break;
		case ButtonIcon::Leaf: {
			sf::ConvexShape leaf(8);
			leaf.setPoint(0, { -s * 0.38f,  s * 0.32f });
			leaf.setPoint(1, { -s * 0.34f, -s * 0.08f });
			leaf.setPoint(2, { -s * 0.10f, -s * 0.34f });
			leaf.setPoint(3, { s * 0.40f, -s * 0.38f });
			leaf.setPoint(4, { s * 0.34f,  s * 0.08f });
			leaf.setPoint(5, { s * 0.08f,  s * 0.34f });
			leaf.setPoint(6, { -s * 0.18f,  s * 0.38f });
			leaf.setPoint(7, { -s * 0.30f,  s * 0.32f });
			leaf.setPosition(c);
			leaf.setFillColor(col);
			if (extraW > 0.f) { leaf.setOutlineColor(col); leaf.setOutlineThickness(extraW); }
			win.draw(leaf);
			if (extraW == 0.f)
				drawStrokeLine(win, { c.x - s * 0.30f, c.y + s * 0.28f }, { c.x + s * 0.22f, c.y - s * 0.20f }, t * 0.65f, useOutline ? outlineCol : m_topCol);
			break;
		}
		case ButtonIcon::Star: {
			sf::ConvexShape stPoly(10);
			for (int i = 0; i < 10; ++i) {
				const float rad = (-90.f + i * 36.f) * (kPi / 180.f);
				const float rr = (i % 2 == 0) ? (s * 0.48f) : (s * 0.22f);
				stPoly.setPoint(static_cast<std::size_t>(i), { std::cos(rad) * rr, std::sin(rad) * rr });
			}
			stPoly.setPosition(c);
			stPoly.setFillColor(col);
			if (extraW > 0.f) { stPoly.setOutlineColor(col); stPoly.setOutlineThickness(extraW); }
			win.draw(stPoly);
			break;
		}
		case ButtonIcon::Flame: {
			sf::ConvexShape outer(10);
			outer.setPoint(0, { 0.f,      -s * 0.46f });
			outer.setPoint(1, { s * 0.16f, -s * 0.16f });
			outer.setPoint(2, { s * 0.30f, -s * 0.28f });
			outer.setPoint(3, { s * 0.38f,  s * 0.04f });
			outer.setPoint(4, { s * 0.28f,  s * 0.34f });
			outer.setPoint(5, { 0.f,        s * 0.44f });
			outer.setPoint(6, { -s * 0.28f,  s * 0.34f });
			outer.setPoint(7, { -s * 0.38f,  s * 0.04f });
			outer.setPoint(8, { -s * 0.26f, -s * 0.14f });
			outer.setPoint(9, { -s * 0.12f, -s * 0.08f });
			outer.setPosition(c);
			outer.setFillColor(col);
			if (extraW > 0.f) { outer.setOutlineColor(col); outer.setOutlineThickness(extraW); }
			win.draw(outer);
			if (extraW == 0.f) {
				sf::ConvexShape inner(5);
				inner.setPoint(0, { 0.f,      -s * 0.08f });
				inner.setPoint(1, { s * 0.16f,  s * 0.16f });
				inner.setPoint(2, { s * 0.08f,  s * 0.36f });
				inner.setPoint(3, { -s * 0.08f,  s * 0.36f });
				inner.setPoint(4, { -s * 0.16f,  s * 0.16f });
				inner.setPosition(c);
				inner.setFillColor(useOutline ? outlineCol : m_topCol);
				win.draw(inner);
			}
			break;
		}
		case ButtonIcon::None:
			break;
		}
		};

	if (useOutline && m_icon != ButtonIcon::Play)
		drawPass(outlineCol, outlineThick);
	drawPass(fillCol, 0.f);
}
