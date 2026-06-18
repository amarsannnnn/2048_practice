#pragma once

class Board {
private:
    int grid[4][4];
    int score;

    bool slideRowLeft(int row[4], int& scoreGained);

public:
    Board();
    void reset();
    int getTile(int r, int c) const;
    void setTile(int r, int c, int val);
    int getScore() const { return score; }
    void setScore(int s) { score = s; }

    bool spawnTile();
    bool moveLeft();
    bool moveRight();
    bool moveUp();
    bool moveDown();
    bool hasAvailableMoves() const;
    void getGrid(int outGrid[4][4]) const;
    void setGrid(const int inGrid[4][4]);
    int getEmptyCellsCount() const;
};