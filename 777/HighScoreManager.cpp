#include "HighScoreManager.h"
#include <sstream>
#include <ctime>
#include <fstream>

HighScoreManager::HighScoreManager(const std::string& file) : filename(file) {
    loadFromFile();
}

void HighScoreManager::loadFromFile() {
    scores.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        saveToFile();
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string scoreStr, tileStr, dateStr;

        if (std::getline(ss, scoreStr, ',') &&
            std::getline(ss, tileStr, ',') &&
            std::getline(ss, dateStr)) {

            try {
                HighScore hs;
                hs.score = std::stoi(scoreStr);
                hs.maxTile = std::stoi(tileStr);
                hs.date = dateStr;
                scores.push_back(hs);
            }
            catch (...) {}
        }
    }
    file.close();
    sortAndTrim();
}

void HighScoreManager::sortAndTrim() {
    std::sort(scores.begin(), scores.end(),
        [](const HighScore& a, const HighScore& b) {
            if (a.maxTile != b.maxTile) return a.maxTile > b.maxTile;
            return a.score > b.score;
        });

    if (scores.size() > 5) scores.resize(5);
}

void HighScoreManager::saveToFile() {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    for (const auto& hs : scores) {
        file << hs.score << ","
            << hs.maxTile << ","
            << hs.date << "\n";
    }
    file.close();
}

void HighScoreManager::addScore(int score, int maxTile) {
    if (score == 0) return;

    for (const auto& hs : scores) {
        if (hs.score == score && hs.maxTile == maxTile) {
            return;
        }
    }

    std::time_t t = std::time(nullptr);
    std::tm tm_info;
    localtime_s(&tm_info, &t);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &tm_info);

    HighScore hs;
    hs.score = score;
    hs.maxTile = maxTile;
    hs.date = std::string(buffer);

    scores.push_back(hs);
    sortAndTrim();
    saveToFile();
}

void HighScoreManager::clearAll() {
    scores.clear();
    saveToFile();
}