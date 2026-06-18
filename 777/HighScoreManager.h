#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>

struct HighScore {
    int score;
    int maxTile;
    std::string date;
};
class HighScoreManager {
private:
    std::vector<HighScore> scores;
    std::string filename;

    void sortAndTrim();

public:
    HighScoreManager(const std::string& file = "highscores.txt");

    void addScore(int score, int maxTile);
    void loadFromFile();
    void saveToFile();
    void clearAll();
    const std::vector<HighScore>& getTopScores() const { return scores; }
};