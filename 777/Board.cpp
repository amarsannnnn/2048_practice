#include "Board.h"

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
#include <cstdlib>
#include <ctime>
#include <vector>

bool Board::spawnTile() {
    std::vector<std::pair<int, int>> emptyCells;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (grid[r][c] == 0) {
                emptyCells.push_back({ r, c });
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
    int temp[4] = { 0 };
    int targetIdx = 0;

    for (int i = 0; i < 4; ++i) {
        if (row[i] != 0) {
            temp[targetIdx++] = row[i];
        }
    }

    for (int i = 0; i < 3; ++i) {
        if (temp[i] != 0 && temp[i] == temp[i + 1]) {
            temp[i] *= 2;
            scoreGained += temp[i];
            temp[i + 1] = 0;
        }
    }

    int final[4] = { 0 };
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