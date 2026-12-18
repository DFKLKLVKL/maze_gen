#include "maze.h"

#include <iostream>

namespace {
constexpr std::array<Point, 4> directions{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};
}

Maze::Maze(int rows, int cols) : rows_(rows), cols_(cols), cells_(rows * cols) {}

int Maze::size() const { return static_cast<int>(cells_.size()); }
int Maze::id(Point p) const { return p.row * cols_ + p.col; }
Point Maze::point(int id) const { return {id / cols_, id % cols_}; }

int Maze::neighbor(int id, int direction) const {
    const auto p = point(id);
    const auto delta = directions[direction];
    const Point next{p.row + delta.row, p.col + delta.col};
    if (next.row < 0 || next.row >= rows_ || next.col < 0 || next.col >= cols_) {
        return -1;
    }
    return this->id(next);
}

void Maze::open(int id, int direction, int next) {
    cells_[id].walls[direction] = false;
    cells_[next].walls[(direction + 2) % 4] = false;
}

int Maze::passage(int id, int direction) const {
    return cells_[id].walls[direction] ? -1 : neighbor(id, direction);
}

bool Maze::has_wall(int id, int direction) const {
    return cells_[id].walls[direction];
}

void Maze::print(int start, int finish, const std::vector<int>& path) const {
    std::vector<char> marks(size(), ' ');
    for (int id : path) marks[id] = '.';
    marks[start] = 'S';
    marks[finish] = start == finish ? 'B' : 'F';

    for (int row = 0; row < rows_; ++row) {
        for (int col = 0; col < cols_; ++col) {
            std::cout << (cells_[id({row, col})].walls[0] ? "+---" : "+   ");
        }
        std::cout << "+\n";
        for (int col = 0; col < cols_; ++col) {
            const int current = id({row, col});
            std::cout << (cells_[current].walls[3] ? '|' : ' ')
                      << ' ' << marks[current] << ' ';
        }
        std::cout << "|\n";
    }
    for (int col = 0; col < cols_; ++col) std::cout << "+---";
    std::cout << "+\n";
}
