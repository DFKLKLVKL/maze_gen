#pragma once

#include <array>
#include <vector>

struct Point {
    int row;
    int col;
};

struct Cell {
    std::array<bool, 4> walls{{true, true, true, true}};
};

class Maze {
public:
    Maze(int rows, int cols);
    int size() const;
    int id(Point p) const;
    Point point(int id) const;
    int neighbor(int id, int direction) const;
    void open(int id, int direction, int next);
    int passage(int id, int direction) const;
    bool has_wall(int id, int direction) const;
    void print(int start, int finish, const std::vector<int>& path = {}) const;

private:
    int rows_;
    int cols_;
    std::vector<Cell> cells_;
};
