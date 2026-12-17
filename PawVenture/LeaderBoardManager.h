#pragma once
#include <string>
#include <vector>
#include <map>

enum class Difficulty
{
    Easy,
    Medium,
    Hard
};

struct ScoreEntry
{
    std::string playerName;
    int score = 0;
    Difficulty difficulty = Difficulty::Easy;
};

class LeaderboardManager
{
public:
    explicit LeaderboardManager(std::string filePath = "assets/leaderboard.txt");

    bool qualifiesForTop(Difficulty difficulty, int score) const;
    int getBestScore(Difficulty difficulty) const;
    void addScore(const std::string& playerName, int score, Difficulty difficulty);
    std::vector<ScoreEntry> getTopScores(Difficulty difficulty) const;

    static std::string difficultyToString(Difficulty difficulty);

private:
    void loadFromFile();
    void saveToFile() const;
    void seedDefaultsIfEmpty();
    void sortAndTrim(Difficulty difficulty);

    static constexpr std::size_t kMaxEntriesPerDifficulty = 5;
    std::string m_filePath;
    std::map<Difficulty, std::vector<ScoreEntry>> m_boards;
};