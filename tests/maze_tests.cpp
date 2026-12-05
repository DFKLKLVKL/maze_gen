#include "generation/generation.h"
#include "search/search.h"

#include <cassert>
#include <iostream>

void check_generated_maze(const Maze& maze) {
    int passages = 0;
    for (int cell = 0; cell < maze.size(); ++cell) {
        for (int direction = 0; direction < 4; ++direction) {
            const int next = maze.passage(cell, direction);
            if (next < 0) continue;
            assert(maze.passage(next, (direction + 2) % 4) == cell);
            ++passages;
        }

        const auto bfs_path = bfs(maze, 0, cell).path;
        const auto astar_path = astar(maze, 0, cell).path;
        assert(!bfs_path.empty());
        assert(bfs_path.front() == 0 && bfs_path.back() == cell);
        assert(bfs_path == astar_path);
    }

    // Every passage is counted from both ends.
    assert(passages == 2 * (maze.size() - 1));
}

void test_generation() {
    std::mt19937 random(42);
    for (const Point dimensions : {Point{1, 1}, Point{1, 8}, Point{8, 1}, Point{5, 7}}) {
        Maze dfs_maze(dimensions.row, dimensions.col);
        generate_dfs(dfs_maze, random);
        check_generated_maze(dfs_maze);

        Maze kruskal_maze(dimensions.row, dimensions.col);
        generate_kruskal(kruskal_maze, random);
        check_generated_maze(kruskal_maze);
    }
}

void test_shortest_path() {
    Maze maze(2, 2);
    assert(bfs(maze, 0, 1).path.empty());
    assert(astar(maze, 0, 1).path.empty());

    // The top cells have a direct passage and a longer route around the square.
    maze.open(0, 1, 1);
    maze.open(0, 2, 2);
    maze.open(2, 1, 3);
    maze.open(3, 0, 1);

    const std::vector<int> shortest{0, 1};
    assert(bfs(maze, 0, 1).path == shortest);
    assert(astar(maze, 0, 1).path == shortest);

    const std::vector<int> same_cell{0};
    assert(bfs(maze, 0, 0).path == same_cell);
    assert(astar(maze, 0, 0).path == same_cell);
}

int main() {
    test_generation();
    test_shortest_path();
    std::cout << "All maze tests passed.\n";
}
