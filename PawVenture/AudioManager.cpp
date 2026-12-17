#include "AudioManager.h"
#include <cmath>
#include <algorithm>
#include <filesystem>
#include <string>

namespace
{
	constexpr unsigned int kSampleRate = 44100;
	constexpr double kPi = 3.14159265358979323846;

	double clamp01(double x) { return std::clamp(x, 0.0, 1.0); }
	double smoothstep(double x) { x = clamp01(x); return x * x * (3.0 - 2.0 * x); }
	double lerp(double a, double b, double t) { return a + (b - a) * t; }

	// Deterministic lightweight noise for soft grass-slide & meadow breeze (no <random> overhead)
	double nextNoise(std::uint32_t& seed)
	{
		seed = seed * 1664525u + 1013904223u;
		return (static_cast<double>(seed) / 2147483648.0) - 1.0;
	}

	// Adds a warm circular echo (wraps seamlessly around music loops)
	void addLoopEcho(std::vector<double>& mix, double delaySec, double gain)
	{
		const std::size_t n = mix.size();
		const std::size_t d = static_cast<std::size_t>(delaySec * kSampleRate) % n;
		const std::vector<double> dry = mix;
		for (std::size_t i = 0; i < n; ++i)
			mix[(i + d) % n] += dry[i] * gain;
	}

	// Adds a gentle room reflection tail to one-shot SFX
	void addRoomEcho(std::vector<double>& mix, double delaySec, double gain)
	{
		const std::size_t d = static_cast<std::size_t>(delaySec * kSampleRate);
		for (std::size_t i = d; i < mix.size(); ++i)
			mix[i] += mix[i - d] * gain;
	}

	// Peak-normalizes and loads mono PCM samples into an SFML 3 SoundBuffer (prevents clipping)
	bool toBuffer(const std::vector<double>& mix, sf::SoundBuffer& out, float peakLevel)
	{
		double peak = 0.0;
		for (double s : mix) peak = std::max(peak, std::abs(s));
		const double scale = (peak > 1e-6) ? (peakLevel * 32767.0 / peak) : 0.0;

		std::vector<std::int16_t> pcm(mix.size());
		for (std::size_t i = 0; i < mix.size(); ++i)
			pcm[i] = static_cast<std::int16_t>(std::clamp(mix[i] * scale, -32767.0, 32767.0));

		const std::vector<sf::SoundChannel> mono = { sf::SoundChannel::Mono };
		return out.loadFromSamples(pcm.data(), pcm.size(), 1, kSampleRate, mono);
	}

	// Helper to load an optional .wav override from CatRunner_Assets/Audio/
	void tryLoadWav(const std::string& path, sf::SoundBuffer& buf, std::optional<sf::Sound>& snd)
	{
		if (std::filesystem::exists(path) && buf.loadFromFile(path))
			snd.emplace(buf);
	}

	// Soft kalimba/music-box pluck note added into a buffer
	void addKalimbaNote(std::vector<double>& mix, double startSec, double freq, double durSec, double amp, double decay, bool wrap)
	{
		const std::size_t n = mix.size();
		const std::size_t start = static_cast<std::size_t>(startSec * kSampleRate);
		const std::size_t len = static_cast<std::size_t>(durSec * kSampleRate);
		const double w = 2.0 * kPi * freq;

		for (std::size_t i = 0; i < len; ++i)
		{
			const std::size_t idx = start + i;
			if (!wrap && idx >= n) break;
			const double t = static_cast<double>(i) / kSampleRate;
			const double attack = std::min(1.0, t / 0.008);
			const double env = attack * std::exp(-t * decay);
			const double tone = 0.78 * std::sin(w * t)
				+ 0.16 * std::sin(2.0 * w * t) * std::exp(-t * decay * 2.0)
				+ 0.06 * std::sin(3.0 * w * t) * std::exp(-t * decay * 3.5);
			mix[idx % n] += amp * env * tone;
		}
	}

	// Warm slow chord pad blended with a smooth raised-cosine envelope (zero click at edges)
	void addWarmChord(std::vector<double>& mix, double startSec, double durSec, const double freqs[4], double amp)
	{
		const std::size_t n = mix.size();
		const std::size_t start = static_cast<std::size_t>(startSec * kSampleRate);
		const std::size_t len = static_cast<std::size_t>(durSec * kSampleRate);

		for (std::size_t i = 0; i < len; ++i)
		{
			const double t = static_cast<double>(i) / kSampleRate;
			const double u = static_cast<double>(i) / static_cast<double>(len);
			const double env = 0.5 - 0.5 * std::cos(2.0 * kPi * u);
			const double shimmer = 1.0 + 0.05 * std::sin(2.0 * kPi * 1.1 * t);
			double chord = 0.0;
			for (int k = 0; k < 4; ++k)
			{
				const double w = 2.0 * kPi * freqs[k];
				chord += std::sin(w * t) + 0.08 * std::sin(2.0 * w * t);
			}
			// Soft bass root one octave below
			chord += 0.55 * std::sin(kPi * freqs[0] * t);
			mix[(start + i) % n] += amp * env * shimmer * (chord * 0.22);
		}
	}

	// Shared cozy meadow chord progression: Fmaj7 -> Em7 -> Dm7 -> Cmaj7
	const double kChords[4][4] = {
		{ 174.61, 220.00, 261.63, 329.63 }, // Fmaj7
		{ 164.81, 196.00, 246.94, 293.66 }, // Em7
		{ 146.83, 174.61, 220.00, 261.63 }, // Dm7
		{ 130.81, 164.81, 196.00, 246.94 }  // Cmaj7
	};
}

// ============================================================================
// 1. CONSTRUCTOR: Synthesize Cozy Audio & Apply Optional Custom File Overrides
// ============================================================================
AudioManager::AudioManager()
{
	generateMeadowMusic();
	generateCalmAmbient();
	generateMeow();
	generateUiAndGameSfx();
	loadCustomOverrides();
	applyVolumes();
}

void AudioManager::loadCustomOverrides()
{
	const std::string dir = "CatRunner_Assets/Audio/";
	if (std::filesystem::exists(dir + "music.ogg") && m_meadowFile.openFromFile(dir + "music.ogg")) {
		m_hasMeadowFile = true;
		m_meadowFile.setLooping(true);
	}
	if (std::filesystem::exists(dir + "calm.ogg") && m_calmFile.openFromFile(dir + "calm.ogg")) {
		m_hasCalmFile = true;
		m_calmFile.setLooping(true);
	}
	tryLoadWav(dir + "hover.wav", m_hoverBuffer, m_hoverSound);
	tryLoadWav(dir + "click.wav", m_clickBuffer, m_clickSound);
	tryLoadWav(dir + "jump.wav", m_jumpBuffer, m_jumpSound);
	tryLoadWav(dir + "slide.wav", m_slideBuffer, m_slideSound);
	tryLoadWav(dir + "coin.wav", m_coinBuffer, m_coinSound);
	tryLoadWav(dir + "fish.wav", m_fishBuffer, m_fishSound);
	tryLoadWav(dir + "meow.wav", m_meowBuffer, m_meowSound);
}

// ============================================================================
// 2. MUSIC TRACKS: Gentle Meadow Theme & Ultra-Calm Post-Collision Ambient
// ============================================================================
void AudioManager::generateMeadowMusic()
{
	// 125 BPM, 8 bars (15.36s seamless loop — exact integer sample counts at 44.1 kHz)
	const double beat = 0.48;
	const double eighth = beat * 0.5;
	const double bar = beat * 4.0;
	const double totalSec = bar * 8.0; // 15.36s
	const std::size_t n = static_cast<std::size_t>(std::lround(totalSec * kSampleRate));
	std::vector<double> mix(n, 0.0);

	// Sunny, uplifting meadow chords: Fmaj7 -> G6 -> Em7 -> Am7 | Dm7 -> G -> Cmaj7 -> turnaround
	const double chords[8][4] = {
		{ 174.61, 220.00, 261.63, 329.63 }, // Fmaj7
		{ 196.00, 246.94, 293.66, 329.63 }, // G6
		{ 164.81, 196.00, 246.94, 293.66 }, // Em7
		{ 164.81, 196.00, 220.00, 261.63 }, // Am7
		{ 174.61, 220.00, 261.63, 293.66 }, // Dm7
		{ 196.00, 246.94, 293.66, 392.00 }, // G
		{ 164.81, 196.00, 246.94, 261.63 }, // Cmaj7
		{ 164.81, 196.00, 246.94, 329.63 }  // Cmaj7 (turnaround)
	};

	// Warm root/fifth bass notes per bar
	const double bassRoot[8] = { 87.31,  98.00,  82.41, 110.00, 146.83,  98.00, 130.81, 130.81 };
	const double bassFifth[8] = { 130.81, 146.83, 123.47, 164.81, 110.00, 146.83,  98.00, 123.47 };

	// Rolling eighth-note kalimba arpeggio (breezy forward momentum)
	const double arp[8][8] = {
		{ 349.23, 440.00, 523.25, 659.25, 523.25, 440.00, 523.25, 659.25 }, // Fmaj7
		{ 392.00, 493.88, 587.33, 659.25, 587.33, 493.88, 587.33, 783.99 }, // G6
		{ 329.63, 392.00, 493.88, 587.33, 493.88, 392.00, 493.88, 587.33 }, // Em7
		{ 440.00, 523.25, 659.25, 783.99, 659.25, 523.25, 493.88, 392.00 }, // Am7
		{ 293.66, 349.23, 440.00, 523.25, 440.00, 349.23, 440.00, 523.25 }, // Dm7
		{ 392.00, 493.88, 587.33, 783.99, 587.33, 493.88, 587.33, 783.99 }, // G
		{ 261.63, 329.63, 392.00, 493.88, 523.25, 493.88, 392.00, 329.63 }, // Cmaj7
		{ 261.63, 329.63, 392.00, 523.25, 493.88, 392.00, 329.63, 293.66 }  // Cmaj7 walk
	};

	// Warm bass pluck (2nd harmonic keeps it clear on laptop speakers)
	auto addBass = [&](double startSec, double freq, double durSec, double amp) {
		const std::size_t start = static_cast<std::size_t>(std::lround(startSec * kSampleRate));
		const std::size_t len = static_cast<std::size_t>(std::lround(durSec * kSampleRate));
		const double w = 2.0 * kPi * freq;
		for (std::size_t i = 0; i < len; ++i) {
			const double t = static_cast<double>(i) / kSampleRate;
			const double env = std::min(1.0, t / 0.012) * std::exp(-t * 5.2);
			const double wave = 0.72 * std::sin(w * t) + 0.38 * std::sin(2.0 * w * t) * std::exp(-t * 7.0);
			mix[(start + i) % n] += amp * env * wave;
		}
		};

	// Gentle breathy flute/ocarina lead note
	auto addFluteNote = [&](double startSec, double freq, double durSec, double amp) {
		const std::size_t start = static_cast<std::size_t>(std::lround(startSec * kSampleRate));
		const std::size_t len = static_cast<std::size_t>(std::lround(durSec * kSampleRate));
		double phase = 0.0;
		for (std::size_t i = 0; i < len; ++i) {
			const double t = static_cast<double>(i) / kSampleRate;
			const double u = static_cast<double>(i) / static_cast<double>(len);
			const double vib = 1.0 + 0.004 * smoothstep(u / 0.3) * std::sin(2.0 * kPi * 5.5 * t);
			phase += 2.0 * kPi * (freq * vib) / kSampleRate;
			const double att = smoothstep(t / 0.035);
			const double rel = (u > 0.72) ? (1.0 - smoothstep((u - 0.72) / 0.28)) : 1.0;
			const double tone = 0.86 * std::sin(phase) + 0.14 * std::sin(2.0 * phase);
			mix[(start + i) % n] += amp * att * rel * tone;
		}
		};

	// Soft muted kick pulse
	auto addSoftKick = [&](double startSec, double amp) {
		const std::size_t start = static_cast<std::size_t>(std::lround(startSec * kSampleRate));
		const std::size_t len = static_cast<std::size_t>(0.16 * kSampleRate);
		double phase = 0.0;
		for (std::size_t i = 0; i < len; ++i) {
			const double t = static_cast<double>(i) / kSampleRate;
			const double f = 58.0 + 75.0 * std::exp(-t * 28.0);
			phase += 2.0 * kPi * f / kSampleRate;
			const double env = std::min(1.0, t / 0.004) * std::exp(-t * 20.0);
			mix[(start + i) % n] += amp * env * std::sin(phase);
		}
		};

	// Feather-light shaker brush
	std::uint32_t seed = 551199u;
	auto addShaker = [&](double startSec, double amp) {
		const std::size_t start = static_cast<std::size_t>(std::lround(startSec * kSampleRate));
		const std::size_t len = static_cast<std::size_t>(0.055 * kSampleRate);
		double prev = 0.0;
		for (std::size_t i = 0; i < len; ++i) {
			const double raw = nextNoise(seed);
			const double hp = raw - prev;
			prev = raw * 0.85;
			const double env = std::sin(kPi * (static_cast<double>(i) / static_cast<double>(len)));
			mix[(start + i) % n] += amp * env * hp;
		}
		};

	// Layer 1–4: Pad, Bass, Arpeggio & Light Percussion across 8 bars
	for (int b = 0; b < 8; ++b)
	{
		const double t0 = b * bar;
		addWarmChord(mix, t0, bar * 1.35, chords[b], 0.34);

		// Bouncy bass (bar 7 walks C3 -> B2 -> A2 -> G2 back into F2!)
		if (b < 7) {
			addBass(t0 + beat * 0.0, bassRoot[b], beat * 1.3, 0.36);
			addBass(t0 + beat * 1.5, bassFifth[b], beat * 0.8, 0.22);
			addBass(t0 + beat * 2.0, bassRoot[b], beat * 1.0, 0.32);
			addBass(t0 + beat * 3.0, bassFifth[b], beat * 0.9, 0.26);
		}
		else {
			addBass(t0 + beat * 0.0, 130.81, beat * 0.95, 0.34); // C3
			addBass(t0 + beat * 1.0, 123.47, beat * 0.95, 0.30); // B2
			addBass(t0 + beat * 2.0, 110.00, beat * 0.95, 0.30); // A2
			addBass(t0 + beat * 3.0, 98.00, beat * 0.95, 0.32); // G2 -> F2
		}

		// Rolling kalimba arpeggio (gentle downbeat accent)
		for (int e = 0; e < 8; ++e) {
			const double accent = (e % 2 == 0) ? 0.21 : 0.14;
			addKalimbaNote(mix, t0 + e * eighth, arp[b][e], 0.72, accent, 5.2, true);
		}

		// Soft heartbeat kick & airy off-beat shaker
		addSoftKick(t0 + beat * 0.0, 0.26);
		addSoftKick(t0 + beat * 2.0, 0.20);
		for (int e = 0; e < 8; ++e)
			addShaker(t0 + e * eighth, (e % 2 == 1) ? 0.040 : 0.018);
	}

	// Layer 5: Breezy, uplifting flute melody
	struct Note { double startBeat; double freq; double durBeats; };
	const Note melody[] = {
		// Bar 0 (Fmaj7)
		{  0.0, 523.25, 1.4 }, {  1.5, 587.33, 0.5 }, {  2.0, 659.25, 1.0 }, {  3.0, 440.00, 1.0 },
		// Bar 1 (G6)
		{  4.0, 493.88, 1.0 }, {  5.0, 587.33, 1.0 }, {  6.0, 659.25, 1.4 }, {  7.5, 587.33, 0.5 },
		// Bar 2 (Em7)
		{  8.0, 783.99, 1.4 }, {  9.5, 659.25, 0.5 }, { 10.0, 587.33, 1.0 }, { 11.0, 493.88, 1.0 },
		// Bar 3 (Am7)
		{ 12.0, 523.25, 1.0 }, { 13.0, 493.88, 0.5 }, { 13.5, 523.25, 0.5 }, { 14.0, 659.25, 1.9 },
		// Bar 4 (Dm7)
		{ 16.0, 698.46, 1.0 }, { 17.0, 659.25, 0.5 }, { 17.5, 587.33, 0.5 }, { 18.0, 523.25, 1.0 }, { 19.0, 440.00, 1.0 },
		// Bar 5 (G)
		{ 20.0, 587.33, 1.0 }, { 21.0, 659.25, 0.5 }, { 21.5, 783.99, 1.4 }, { 23.0, 880.00, 1.0 },
		// Bar 6 (Cmaj7)
		{ 24.0, 783.99, 1.4 }, { 25.5, 659.25, 0.5 }, { 26.0, 523.25, 1.0 }, { 27.0, 587.33, 0.5 }, { 27.5, 659.25, 0.5 },
		// Bar 7 (Turnaround back to C5)
		{ 28.0, 587.33, 1.0 }, { 29.0, 659.25, 1.0 }, { 30.0, 783.99, 1.0 }, { 31.0, 659.25, 0.5 }, { 31.5, 587.33, 0.5 }
	};
	for (const auto& note : melody)
		addFluteNote(note.startBeat * beat, note.freq, note.durBeats * beat, 0.30);

	// Dotted-eighth shimmer echo (wraps cleanly around loop boundary)
	addLoopEcho(mix, 0.36, 0.18);
	addLoopEcho(mix, 0.72, 0.08);

	if (toBuffer(mix, m_meadowBuffer, 0.48f)) {
		m_meadowSound.emplace(m_meadowBuffer);
		m_meadowSound->setLooping(true);
	}
}


void AudioManager::generateCalmAmbient()
{
	const double chordDur = 3.0;
	const double totalSec = chordDur * 4.0;      // 12.0s dreamy ambient loop
	std::vector<double> mix(static_cast<std::size_t>(totalSec * kSampleRate), 0.0);

	// Soft breathing meadow chords + sparse twinkling lullaby drops
	const double chimes[4] = { 659.25, 587.33, 523.25, 392.00 }; // E5, D5, C5, G4
	for (int c = 0; c < 4; ++c) {
		addWarmChord(mix, c * chordDur, chordDur * 1.55, kChords[c], 0.65);
		addKalimbaNote(mix, c * chordDur + 0.5, chimes[c], 2.8, 0.20, 1.4, true);
	}

	// Whisper-soft summer breeze (heavily smoothed noise modulated slowly)
	std::uint32_t seed = 918273u;
	double lp = 0.0;
	for (std::size_t i = 0; i < mix.size(); ++i)
	{
		const double t = static_cast<double>(i) / kSampleRate;
		const double n = nextNoise(seed);
		lp += 0.015 * (n - lp); // Deep gentle low-pass
		const double sway = 0.55 + 0.45 * std::sin(2.0 * kPi * (t / totalSec));
		mix[i] += lp * 0.18 * sway;
	}

	addLoopEcho(mix, 0.55, 0.26);
	addLoopEcho(mix, 1.10, 0.12);

	if (toBuffer(mix, m_calmBuffer, 0.40f)) {
		m_calmSound.emplace(m_calmBuffer);
		m_calmSound->setLooping(true);
	}
}

// ============================================================================
// 3. EXPRESSIVE CAT MEOW (Formant Synthesis: "m - ee - aa/ow - w")
// ============================================================================
// ============================================================================
// 3. EXPRESSIVE CAT MEOW (Klatt Source-Filter + Rosenberg Glottal Pulse)
// ============================================================================
void AudioManager::generateMeow()
{
	// Constant-peak-gain biquad bandpass resonator (Direct Form I for smooth sweeps)
	struct FormantFilter
	{
		double x1 = 0.0, x2 = 0.0, y1 = 0.0, y2 = 0.0;
		double process(double x, double freq, double bw)
		{
			freq = std::clamp(freq, 80.0, kSampleRate * 0.45);
			const double w0 = 2.0 * kPi * freq / kSampleRate;
			const double q = std::max(0.5, freq / bw);
			const double alpha = std::sin(w0) / (2.0 * q);
			const double invA0 = 1.0 / (1.0 + alpha);
			const double b0 = alpha * invA0;
			const double a1 = -2.0 * std::cos(w0) * invA0;
			const double a2 = (1.0 - alpha) * invA0;
			const double y = b0 * (x - x2) - a1 * y1 - a2 * y2;
			x2 = x1; x1 = x;
			y2 = y1; y1 = y;
			return y;
		}
	};

	const double voiceSec = 0.68;
	const double totalSec = 0.90; // Extra tail so echo melts into calm ambient
	const std::size_t n = static_cast<std::size_t>(std::lround(totalSec * kSampleRate));
	std::vector<double> mix(n, 0.0);

	FormantFilter fNasal, f1, f2, f3;
	std::uint32_t seed = 424242u;
	double phase = 0.0, prevG = 0.0;
	double dcX = 0.0, dcY = 0.0;
	double jitterLp = 0.0, breathFast = 0.0, breathSlow = 0.0, outWarm = 0.0;

	for (std::size_t i = 0; i < n; ++i)
	{
		const double t = static_cast<double>(i) / kSampleRate;
		if (t > voiceSec) break;
		const double u = t / voiceSec;

		// Expressive pitch contour: soft rise -> bright peak -> gentle falling cry
		double f0 = 520.0;
		if (u < 0.12)
			f0 = lerp(520.0, 680.0, smoothstep(u / 0.12));
		else if (u < 0.28)
			f0 = lerp(680.0, 860.0, smoothstep((u - 0.12) / 0.16));
		else if (u < 0.58)
			f0 = lerp(860.0, 720.0, smoothstep((u - 0.28) / 0.30));
		else
			f0 = lerp(720.0, 440.0, smoothstep((u - 0.58) / 0.42));

		// Subtle vibrato + organic micro-flutter (prevents robotic stillness)
		const double vibEnv = smoothstep((u - 0.20) / 0.20) * (1.0 - smoothstep((u - 0.72) / 0.28));
		jitterLp += 0.002 * (nextNoise(seed) - jitterLp);
		f0 *= 1.0 + (0.013 * vibEnv * std::sin(2.0 * kPi * 5.8 * t)) + (0.22 * jitterLp);

		// Advance glottal phase & compute Rosenberg vocal-cord pulse (open quotient = 0.42)
		phase += f0 / kSampleRate;
		if (phase >= 1.0) phase -= 1.0;
		constexpr double tp = 0.26, tn = 0.16;
		double g = 0.0;
		if (phase < tp)
			g = 0.5 * (1.0 - std::cos(kPi * phase / tp));
		else if (phase < tp + tn)
			g = std::cos(0.5 * kPi * (phase - tp) / tn);

		// Blend lip-radiated derivative + body, then DC-block
		const double rawVoice = 5.5 * (g - prevG) + 0.55 * (g - 0.23);
		prevG = g;
		dcY = rawVoice - dcX + 0.995 * dcY;
		dcX = rawVoice;

		// Soft band-limited breath puff (strongest as mouth opens/closes)
		const double noise = nextNoise(seed);
		breathFast += 0.26 * (noise - breathFast);
		breathSlow += 0.04 * (noise - breathSlow);
		const double breath = breathFast - breathSlow;
		const double breathEnv = 0.40 + 0.60 * std::exp(-std::pow((u - 0.14) / 0.12, 2.0));
		const double source = dcY + 0.12 * breathEnv * breath;

		// Cat-scaled vowel formant trajectories: "m" -> "ee" -> "aa/ao" -> "w"
		double freq1, bw1, freq2, bw2, freq3, bw3;
		if (u < 0.11) {
			const double k = smoothstep(u / 0.11);
			freq1 = lerp(340.0, 580.0, k);   bw1 = 140.0;
			freq2 = lerp(1150.0, 2050.0, k); bw2 = 220.0;
			freq3 = lerp(2700.0, 3100.0, k); bw3 = 340.0;
		}
		else if (u < 0.30) {
			const double k = smoothstep((u - 0.11) / 0.19);
			freq1 = lerp(580.0, 880.0, k);   bw1 = 130.0;
			freq2 = lerp(2050.0, 2480.0, k); bw2 = 220.0;
			freq3 = lerp(3100.0, 3450.0, k); bw3 = 340.0;
		}
		else if (u < 0.62) {
			const double k = smoothstep((u - 0.30) / 0.32);
			freq1 = lerp(880.0, 1120.0, k);  bw1 = 155.0;
			freq2 = lerp(2480.0, 1620.0, k); bw2 = 240.0;
			freq3 = lerp(3450.0, 2950.0, k); bw3 = 350.0;
		}
		else {
			const double k = smoothstep((u - 0.62) / 0.38);
			freq1 = lerp(1120.0, 480.0, k);  bw1 = 170.0;
			freq2 = lerp(1620.0, 980.0, k);  bw2 = 250.0;
			freq3 = lerp(2950.0, 2550.0, k); bw3 = 380.0;
		}

		// Alternating signs prevent phase notches between adjacent formants
		const double nasalMix = (u < 0.16) ? (1.0 - smoothstep(u / 0.16))
			: (u > 0.80) ? smoothstep((u - 0.80) / 0.20) * 0.5
			: 0.0;

		const double voiced =
			1.00 * f1.process(source, freq1, bw1)
			- 0.72 * f2.process(source, freq2, bw2)
			+ 0.28 * f3.process(source, freq3, bw3)
			+ 0.45 * nasalMix * fNasal.process(source, 310.0, 120.0);

		// Gentle warmth low-pass so it never sounds fizzy on laptop speakers
		outWarm += 0.48 * (voiced - outWarm);

		// Smooth onset and tapered falling tail
		const double onset = smoothstep(t / 0.045);
		const double tail = (u > 0.56) ? std::pow(1.0 - (u - 0.56) / 0.44, 1.35) : 1.0;
		mix[i] = outWarm * onset * tail;
	}

	addRoomEcho(mix, 0.055, 0.16);
	addRoomEcho(mix, 0.120, 0.08);

	if (toBuffer(mix, m_meowBuffer, 0.86f))
		m_meowSound.emplace(m_meowBuffer);
}


// ============================================================================
// 4. CALM GAME SFX: Wood Tick, Soft Click, Jump, Grass Slide, Coin & Fish
// ============================================================================
void AudioManager::generateUiAndGameSfx()
{
	// Hover: ultra-soft wooden tick
	{
		std::vector<double> mix(static_cast<std::size_t>(0.06 * kSampleRate), 0.0);
		addKalimbaNote(mix, 0.0, 520.0, 0.055, 1.0, 55.0, false);
		if (toBuffer(mix, m_hoverBuffer, 0.24f))
			m_hoverSound.emplace(m_hoverBuffer);
	}

	// Click: warm two-note marimba tap
	{
		std::vector<double> mix(static_cast<std::size_t>(0.14 * kSampleRate), 0.0);
		addKalimbaNote(mix, 0.0, 523.25, 0.12, 0.9, 26.0, false); // C5
		addKalimbaNote(mix, 0.035, 783.99, 0.10, 0.7, 28.0, false); // G5
		if (toBuffer(mix, m_clickBuffer, 0.40f))
			m_clickSound.emplace(m_clickBuffer);
	}

	// Jump: gentle airy hop pluck (no harsh laser chirp)
	{
		const std::size_t n = static_cast<std::size_t>(0.18 * kSampleRate);
		std::vector<double> mix(n, 0.0);
		double phase = 0.0;
		for (std::size_t i = 0; i < n; ++i)
		{
			const double t = static_cast<double>(i) / kSampleRate;
			const double u = t / 0.18;
			const double freq = 290.0 + 210.0 * smoothstep(u);
			phase += 2.0 * kPi * freq / kSampleRate;
			const double env = std::min(1.0, t / 0.01) * std::exp(-t * 14.0);
			mix[i] = env * (0.85 * std::sin(phase) + 0.15 * std::sin(2.0 * phase));
		}
		if (toBuffer(mix, m_jumpBuffer, 0.40f))
			m_jumpSound.emplace(m_jumpBuffer);
	}

	// Slide: soft meadow grass brush
	{
		const std::size_t n = static_cast<std::size_t>(0.24 * kSampleRate);
		std::vector<double> mix(n, 0.0);
		std::uint32_t seed = 13579u;
		double lp = 0.0, prev = 0.0;
		for (std::size_t i = 0; i < n; ++i)
		{
			const double u = static_cast<double>(i) / n;
			const double raw = nextNoise(seed);
			lp += 0.12 * (raw - lp);
			const double softBand = lp - prev * 0.85;
			prev = lp;
			const double env = std::sin(kPi * u) * (1.0 - 0.35 * u);
			mix[i] = softBand * env;
		}
		if (toBuffer(mix, m_slideBuffer, 0.28f))
			m_slideSound.emplace(m_slideBuffer);
	}

	// Coin: delicate music-box bell chime (G5 -> C6)
	{
		std::vector<double> mix(static_cast<std::size_t>(0.36 * kSampleRate), 0.0);
		addKalimbaNote(mix, 0.0, 783.99, 0.28, 0.8, 12.0, false);  // G5
		addKalimbaNote(mix, 0.055, 1046.50, 0.30, 0.9, 10.0, false); // C6
		addRoomEcho(mix, 0.08, 0.18);
		if (toBuffer(mix, m_coinBuffer, 0.38f))
			m_coinSound.emplace(m_coinBuffer);
	}

	// Fish: warm happy three-note harp sparkle (D5 -> F#5 -> A5)
	{
		std::vector<double> mix(static_cast<std::size_t>(0.42 * kSampleRate), 0.0);
		addKalimbaNote(mix, 0.0, 587.33, 0.30, 0.75, 10.0, false); // D5
		addKalimbaNote(mix, 0.06, 739.99, 0.30, 0.80, 9.5, false); // F#5
		addKalimbaNote(mix, 0.12, 880.00, 0.30, 0.90, 8.5, false); // A5
		addRoomEcho(mix, 0.09, 0.20);
		if (toBuffer(mix, m_fishBuffer, 0.42f))
			m_fishSound.emplace(m_fishBuffer);
	}
}

// ============================================================================
// 5. PLAYBACK, MOOD CROSSFADING & SMOOTH VOLUME DUCKING
// ============================================================================
void AudioManager::startMusic()
{
	if (m_hasMeadowFile) {
		if (m_meadowFile.getStatus() != sf::SoundSource::Status::Playing) m_meadowFile.play();
	}
	else if (m_meadowSound) {
		if (m_meadowSound->getStatus() != sf::SoundSource::Status::Playing) m_meadowSound->play();
	}

	if (m_hasCalmFile) {
		if (m_calmFile.getStatus() != sf::SoundSource::Status::Playing) m_calmFile.play();
	}
	else if (m_calmSound) {
		if (m_calmSound->getStatus() != sf::SoundSource::Status::Playing) m_calmSound->play();
	}

	m_calmBlend = (m_mood == AudioMood::Playing) ? 0.f : 1.f;
	applyVolumes();
}

void AudioManager::setMood(AudioMood mood)
{
	m_mood = mood;
}

void AudioManager::resetRunAudio()
{
	m_meowPlayedForRun = false;
}

void AudioManager::update(float dt)
{
	dt = std::clamp(dt, 0.f, 0.05f);

	// Crossfade between Meadow theme (Playing) and Calm Ambient (Menu / Paused / GameOver)
	const float targetBlend = (m_mood == AudioMood::Playing) ? 0.f : 1.f;
	const float blendRate = (m_mood == AudioMood::GameOver) ? 1.1f : 2.0f;
	m_calmBlend += (targetBlend - m_calmBlend) * std::min(1.f, dt * blendRate);

	// Smoothly duck music whenever the collision meow is playing or game is paused
	const bool meowPlaying = m_meowSound && (m_meowSound->getStatus() == sf::SoundSource::Status::Playing);
	float targetDuck = 1.f;
	if (meowPlaying)                        targetDuck = 0.14f;
	else if (m_mood == AudioMood::Paused)   targetDuck = 0.55f;
	else if (m_mood == AudioMood::GameOver) targetDuck = 0.65f;
	else if (m_mood == AudioMood::Menu)     targetDuck = 0.80f;

	const float duckRate = meowPlaying ? 10.f : 1.6f;
	m_duckFactor += (targetDuck - m_duckFactor) * std::min(1.f, dt * duckRate);

	applyVolumes();
}

void AudioManager::setMusicMuted(bool muted)
{
	m_musicMuted = muted;
	applyVolumes();
}

void AudioManager::setMusicVolume(float volume)
{
	m_musicVolume = std::clamp(volume, 0.f, 100.f);
	if (m_musicVolume > 0.f && m_musicMuted)
		m_musicMuted = false;
	applyVolumes();
}

void AudioManager::applyVolumes()
{
	const float base = m_musicMuted ? 0.f : (m_musicVolume * m_duckFactor);
	const float meadowVol = base * (1.f - m_calmBlend);
	const float calmVol = base * m_calmBlend;

	if (m_hasMeadowFile)   m_meadowFile.setVolume(meadowVol);
	else if (m_meadowSound) m_meadowSound->setVolume(meadowVol);

	if (m_hasCalmFile)     m_calmFile.setVolume(calmVol);
	else if (m_calmSound)  m_calmSound->setVolume(calmVol);
}

void AudioManager::playHoverSound()
{
	if (!m_sfxMuted && m_hoverSound) { m_hoverSound->setVolume(45.f); m_hoverSound->play(); }
}

void AudioManager::playClickSound()
{
	if (!m_sfxMuted && m_clickSound) { m_clickSound->setVolume(65.f); m_clickSound->play(); }
}

void AudioManager::playJumpSound()
{
	if (!m_sfxMuted && m_jumpSound) { m_jumpSound->setVolume(65.f); m_jumpSound->play(); }
}

void AudioManager::playSlideSound()
{
	if (!m_sfxMuted && m_slideSound) { m_slideSound->setVolume(60.f); m_slideSound->play(); }
}

void AudioManager::playCoinSound()
{
	if (!m_sfxMuted && m_coinSound) { m_coinSound->setVolume(60.f); m_coinSound->play(); }
}

void AudioManager::playFishSound()
{
	if (!m_sfxMuted && m_fishSound) { m_fishSound->setVolume(65.f); m_fishSound->play(); }
}

void AudioManager::playCollisionMeow()
{
	if (m_meowPlayedForRun) return; // Guarantees meow plays ONLY once per collision
	m_meowPlayedForRun = true;

	if (!m_sfxMuted && m_meowSound) {
		m_meowSound->setVolume(95.f);
		m_meowSound->play();
	}
}
