#pragma once

class Board {
private:
    int grid[4][4];
    int score;

public:
    Board();
    void reset();
    int getTile(int r, int c) const;
    void setTile(int r, int c, int val);
    int getScore() const { return score; }
    bool spawnTile();

    bool slideRowLeft(int row[4], int& scoreGained);
    bool moveLeft();

    bool moveRight();
    bool moveUp();
    bool moveDown();
    bool hasAvailableMoves() const;
};