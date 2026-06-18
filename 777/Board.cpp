#include "Board.h"
#include <cstdlib>
#include <ctime>
#include <vector>

Board::Board() {
    reset();
}

void Board::reset() {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            grid[r][c] = 0;
        }
    }
    score = 0;
}

int Board::getTile(int r, int c) const {
    if (r >= 0 && r < 4 && c >= 0 && c < 4) {
        return grid[r][c];
    }
    return 0;
}

void Board::setTile(int r, int c, int val) {
    if (r >= 0 && r < 4 && c >= 0 && c < 4) {
        grid[r][c] = val;
    }
}

bool Board::spawnTile() {
    std::vector<std::pair<int, int>> emptyCells;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (grid[r][c] == 0) {
                emptyCells.push_back({r, c});
            }
        }
    }

    if (emptyCells.empty()) {
        return false;
    }

    int idx = std::rand() % emptyCells.size();
    int val = (std::rand() % 100 < 90) ? 2 : 4;
    grid[emptyCells[idx].first][emptyCells[idx].second] = val;
    return true;
}

bool Board::slideRowLeft(int row[4], int& scoreGained) {
    bool moved = false;
    int temp[4] = {0};
    int targetIdx = 0;

    // Переписываем все ненулевые элементы в temp
    for (int i = 0; i < 4; ++i) {
        if (row[i] != 0) {
            temp[targetIdx++] = row[i];
        }
    }

    // ===== слияние =====
    for (int i = 0; i < 3; ++i) {
        if (temp[i] != 0 && temp[i] == temp[i + 1]) {
            temp[i] *= 2;
            scoreGained += temp[i];
            temp[i + 1] = 0; // Очищаем вторую плитку
        }
    }

    // ===== повторное сжатие =====
    int final[4] = {0};
    int finalIdx = 0;
    for (int i = 0; i < 4; ++i) {
        if (temp[i] != 0) {
            final[finalIdx++] = temp[i];
        }
    }

    for (int i = 0; i < 4; ++i) {
        if (row[i] != final[i]) {
            moved = true;
            row[i] = final[i];
        }
    }
    return moved;
}

bool Board::moveLeft() {
    bool totalMoved = false;
    int totalScoreGained = 0;

    for (int i = 0; i < 4; ++i) {
        int row[4];
        for (int j = 0; j < 4; ++j) {
            row[j] = grid[i][j];
        }

        int scoreGained = 0;
        if (slideRowLeft(row, scoreGained)) {
            totalMoved = true;
            totalScoreGained += scoreGained;
            for (int j = 0; j < 4; ++j) {
                grid[i][j] = row[j];
            }
        }
    }

    if (totalMoved) {
        score += totalScoreGained;
        spawnTile();
    }
    return totalMoved;
}

bool Board::moveRight() {
    bool totalMoved = false;
    int totalScoreGained = 0;

    for (int i = 0; i < 4; ++i) {
        int row[4];
        for (int j = 0; j < 4; ++j) {
            row[j] = grid[i][3 - j];
        }

        int scoreGained = 0;
        if (slideRowLeft(row, scoreGained)) {
            totalMoved = true;
            totalScoreGained += scoreGained;
            for (int j = 0; j < 4; ++j) {
                grid[i][3 - j] = row[j];
            }
        }
    }

    if (totalMoved) {
        score += totalScoreGained;
        spawnTile();
    }
    return totalMoved;
}

bool Board::moveUp() {
    bool totalMoved = false;
    int totalScoreGained = 0;

    for (int j = 0; j < 4; ++j) {
        int row[4];
        for (int i = 0; i < 4; ++i) {
            row[i] = grid[i][j];
        }

        int scoreGained = 0;
        if (slideRowLeft(row, scoreGained)) {
            totalMoved = true;
            totalScoreGained += scoreGained;
            for (int i = 0; i < 4; ++i) {
                grid[i][j] = row[i];
            }
        }
    }

    if (totalMoved) {
        score += totalScoreGained;
        spawnTile();
    }
    return totalMoved;
}

bool Board::moveDown() {
    bool totalMoved = false;
    int totalScoreGained = 0;

    for (int j = 0; j < 4; ++j) {
        int row[4];
        for (int i = 0; i < 4; ++i) {
            row[i] = grid[3 - i][j];
        }

        int scoreGained = 0;
        if (slideRowLeft(row, scoreGained)) {
            totalMoved = true;
            totalScoreGained += scoreGained;
            for (int i = 0; i < 4; ++i) {
                grid[3 - i][j] = row[i];
            }
        }
    }

    if (totalMoved) {
        score += totalScoreGained;
        spawnTile();
    }
    return totalMoved;
}

bool Board::hasAvailableMoves() const {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (grid[r][c] == 0) return true;
        }
    }

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            int val = grid[r][c];
            if (c < 3 && grid[r][c + 1] == val) return true;
            if (r < 3 && grid[r + 1][c] == val) return true;
        }
    }

    return false;
}

void Board::getGrid(int outGrid[4][4]) const {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            outGrid[r][c] = grid[r][c];
        }
    }
}

void Board::setGrid(const int inGrid[4][4]) {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            grid[r][c] = inGrid[r][c];
        }
    }
}

int Board::getEmptyCellsCount() const {
    int count = 0;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (grid[r][c] == 0) count++;
        }
    }
    return count;
}