#include "LeaderboardManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <filesystem>

LeaderboardManager::LeaderboardManager(std::string filePath)
    : m_filePath(std::move(filePath))
{
    loadFromFile();
    seedDefaultsIfEmpty();
}

std::string LeaderboardManager::difficultyToString(Difficulty difficulty)
{
    switch (difficulty)
    {
    case Difficulty::Easy:   return "EASY";
    case Difficulty::Medium: return "MEDIUM";
    case Difficulty::Hard:   return "HARD";
    }
    return "EASY";
}

bool LeaderboardManager::qualifiesForTop(Difficulty difficulty, int score) const
{
    if (score <= 0)
        return false;

    const auto it = m_boards.find(difficulty);
    if (it == m_boards.end() || it->second.size() < kMaxEntriesPerDifficulty)
        return true;

    return score > it->second.back().score;
}

int LeaderboardManager::getBestScore(Difficulty difficulty) const
{
    const auto it = m_boards.find(difficulty);
    if (it == m_boards.end() || it->second.empty())
        return 0;

    return it->second.front().score;
}

void LeaderboardManager::addScore(const std::string& playerName, int score, Difficulty difficulty)
{
    if (score <= 0)
        return;

    std::string cleanName = playerName;
    cleanName.erase(
        std::remove_if(cleanName.begin(), cleanName.end(),
            [](unsigned char c) { return c == '\n' || c == '\r' || c == '\t'; }),
        cleanName.end());

    if (cleanName.empty())
        cleanName = "Player";
    if (cleanName.size() > 14)
        cleanName = cleanName.substr(0, 14);

    m_boards[difficulty].push_back({ cleanName, score, difficulty });
    sortAndTrim(difficulty);
    saveToFile();
}

std::vector<ScoreEntry> LeaderboardManager::getTopScores(Difficulty difficulty) const
{
    const auto it = m_boards.find(difficulty);
    if (it == m_boards.end())
        return {};
    return it->second;
}

void LeaderboardManager::sortAndTrim(Difficulty difficulty)
{
    auto& list = m_boards[difficulty];
    std::stable_sort(list.begin(), list.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score > b.score;
        });

    if (list.size() > kMaxEntriesPerDifficulty)
        list.resize(kMaxEntriesPerDifficulty);
}

void LeaderboardManager::loadFromFile()
{
    m_boards.clear();
    if (!std::filesystem::exists(m_filePath))
        return;

    std::ifstream in(m_filePath);
    if (!in.is_open())
        return;

    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;

        std::istringstream iss(line);
        int diffInt = 0;
        int score = 0;
        std::string name;

        if (iss >> diffInt >> score)
        {
            std::getline(iss >> std::ws, name);
            if (name.empty())
                name = "Player";

            Difficulty diff = Difficulty::Easy;
            if (diffInt == 1) diff = Difficulty::Medium;
            else if (diffInt == 2) diff = Difficulty::Hard;

            m_boards[diff].push_back({ name, score, diff });
        }
    }

    sortAndTrim(Difficulty::Easy);
    sortAndTrim(Difficulty::Medium);
    sortAndTrim(Difficulty::Hard);
}

void LeaderboardManager::saveToFile() const
{
    const std::filesystem::path path(m_filePath);
    if (path.has_parent_path())
        std::filesystem::create_directories(path.parent_path());

    std::ofstream out(m_filePath, std::ios::trunc);
    if (!out.is_open())
        return;

    for (const auto& [diff, entries] : m_boards)
    {
        const int diffInt = static_cast<int>(diff);
        for (const auto& entry : entries)
        {
            out << diffInt << ' ' << entry.score << ' ' << entry.playerName << '\n';
        }
    }
}

void LeaderboardManager::seedDefaultsIfEmpty()
{
    bool changed = false;

    if (m_boards[Difficulty::Easy].empty())
    {
        m_boards[Difficulty::Easy] = {
            { "Whiskers", 150, Difficulty::Easy },
            { "Mittens",  110, Difficulty::Easy },
            { "Oliver",    80, Difficulty::Easy },
            { "Luna",      50, Difficulty::Easy },
            { "Simba",     30, Difficulty::Easy }
        };
        changed = true;
    }

    if (m_boards[Difficulty::Medium].empty())
    {
        m_boards[Difficulty::Medium] = {
            { "Shadow",   200, Difficulty::Medium },
            { "Ginger",   150, Difficulty::Medium },
            { "Cleo",     110, Difficulty::Medium },
            { "Bella",     70, Difficulty::Medium },
            { "Milo",      40, Difficulty::Medium }
        };
        changed = true;
    }

    if (m_boards[Difficulty::Hard].empty())
    {
        m_boards[Difficulty::Hard] = {
            { "Tiger",    250, Difficulty::Hard },
            { "Panther",  180, Difficulty::Hard },
            { "Nala",     130, Difficulty::Hard },
            { "Felix",     90, Difficulty::Hard },
            { "Jasper",    50, Difficulty::Hard }
        };
        changed = true;
    }

    if (changed)
        saveToFile();
}