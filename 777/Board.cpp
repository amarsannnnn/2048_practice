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