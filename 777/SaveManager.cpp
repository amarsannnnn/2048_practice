#include "SaveManager.h"
#include <fstream>
#include <sstream>

bool SaveManager::save(const std::string& filename, const GameState& state) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    // Сохраняем сетку 4x4
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            file << state.grid[r][c] << (c == 3 ? "" : " ");
        }
        file << "\n";
    }

    // Сохраняем метаданные
    file << state.score << "\n";
    file << state.best << "\n";
    file << state.moves << "\n";
    file << state.time << "\n";

    file.close();
    return true;
}

bool SaveManager::load(const std::string& filename, GameState& state) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    // Загружаем сетку 4x4
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (!(file >> state.grid[r][c])) {
                file.close();
                return false;
            }
            if (state.grid[r][c] < 0) {
                file.close();
                return false;
            }
        }
    }

    // Загружаем метаданные
    if (!(file >> state.score)) { file.close(); return false; }
    if (!(file >> state.best)) { file.close(); return false; }
    if (!(file >> state.moves)) { file.close(); return false; }
    if (!(file >> state.time)) { file.close(); return false; }

    // Валидация
    if (state.score < 0 || state.best < 0 || state.moves < 0 || state.time < 0) {
        file.close();
        return false;
    }

    file.close();
    return true;
}

bool SaveManager::exists(const std::string& filename) {
    std::ifstream file(filename);
    bool ok = file.good();
    file.close();
    return ok;
}