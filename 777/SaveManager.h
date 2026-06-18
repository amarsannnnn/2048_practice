#pragma once
#include <string>
#include <fstream>
#include <vector>
#include "Board.h"

// Структура для хранения состояния игры
struct GameState {
    int grid[4][4];
    int score;
    int best;
    int moves;
    float time;
};

class SaveManager {
public:
    // Сохранить игру
    static bool save(const std::string& filename, const GameState& state);

    // Загрузить игру
    static bool load(const std::string& filename, GameState& state);

    // Проверить, есть ли сохранение
    static bool exists(const std::string& filename);
};