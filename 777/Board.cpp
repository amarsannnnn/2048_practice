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