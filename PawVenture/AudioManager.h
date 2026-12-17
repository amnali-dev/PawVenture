#pragma once
#include <SFML/Audio.hpp>
#include <optional>
#include <vector>
#include <cstdint>

enum class AudioMood { Menu, Playing, Paused, GameOver };

class AudioManager
{
public:
	AudioManager();

	void startMusic();
	void update(float dt);          // Drives smooth volume ducking & calm crossfades
	void setMood(AudioMood mood);
	void resetRunAudio();           // Re-arms the one-time collision meow for a new run

	void setMusicMuted(bool muted);
	bool isMusicMuted() const { return m_musicMuted; }

	void setSfxMuted(bool muted) { m_sfxMuted = muted; }
	bool isSfxMuted() const { return m_sfxMuted; }

	void setMusicVolume(float volume);
	float getMusicVolume() const { return m_musicVolume; }

	void playHoverSound();
	void playClickSound();
	void playJumpSound();
	void playSlideSound();
	void playCoinSound();
	void playFishSound();
	void playCollisionMeow();

private:
	void generateMeadowMusic();
	void generateCalmAmbient();
	void generateMeow();
	void generateUiAndGameSfx();
	void loadCustomOverrides();
	void applyVolumes();

	// Optional file-based music overrides (music.ogg / calm.ogg)
	sf::Music m_meadowFile, m_calmFile;
	bool m_hasMeadowFile = false, m_hasCalmFile = false;

	// Synthesized looping music buffers & players
	sf::SoundBuffer m_meadowBuffer, m_calmBuffer;
	std::optional<sf::Sound> m_meadowSound, m_calmSound;

	// SFX buffers & players
	sf::SoundBuffer m_hoverBuffer, m_clickBuffer, m_jumpBuffer, m_slideBuffer;
	sf::SoundBuffer m_coinBuffer, m_fishBuffer, m_meowBuffer;
	std::optional<sf::Sound> m_hoverSound, m_clickSound, m_jumpSound, m_slideSound;
	std::optional<sf::Sound> m_coinSound, m_fishSound, m_meowSound;

	// Mix & state controls
	AudioMood m_mood = AudioMood::Menu;
	bool m_musicMuted = false;
	bool m_sfxMuted = false;
	bool m_meowPlayedForRun = false;
	float m_musicVolume = 60.f;
	float m_calmBlend = 1.f;        // 0.0 = Meadow theme, 1.0 = Calm ambient
	float m_duckFactor = 1.f;       // Smoothly lowers music during meow / pause
};
