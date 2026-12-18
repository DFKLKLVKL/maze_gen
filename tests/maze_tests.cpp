#include "generation/generation.h"
#include "search/search.h"

#include <array>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

#define CHECK(condition) do { \
    if (!(condition)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": CHECK(" \
                  << #condition << ") failed\n"; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

namespace {
using Generator = void (*)(Maze&, std::mt19937&);
using Search = SearchResult (*)(const Maze&, int, int);
constexpr std::array<Generator, 2> generators{generate_dfs, generate_kruskal};
constexpr std::array<Search, 2> searches{bfs, astar};
constexpr std::array<Point, 5> dimensions{
    Point{1, 1}, Point{1, 8}, Point{8, 1}, Point{5, 7}, Point{20, 20}
};

void check_path(const Maze& maze, const std::vector<int>& path, int start, int finish) {
    CHECK(!path.empty());
    CHECK(path.front() == start);
    CHECK(path.back() == finish);
    std::vector<bool> visited(maze.size());
    for (std::size_t i = 0; i < path.size(); ++i) {
        const int cell = path[i];
        CHECK(cell >= 0 && cell < maze.size());
        CHECK(!visited[cell]);
        visited[cell] = true;
        if (i == 0) continue;
        bool adjacent = false;
        for (int direction = 0; direction < 4; ++direction) {
            if (maze.passage(path[i - 1], direction) == cell) adjacent = true;
        }
        CHECK(adjacent);
    }
}

void check_generated_maze(const Maze& maze) {
    int passages = 0;
    for (int cell = 0; cell < maze.size(); ++cell) {
        for (int direction = 0; direction < 4; ++direction) {
            const int neighbor = maze.neighbor(cell, direction);
            const int next = maze.passage(cell, direction);
            if (neighbor < 0) {
                CHECK(maze.has_wall(cell, direction));
                CHECK(next == -1);
            } else {
                CHECK(maze.has_wall(cell, direction) ==
                      maze.has_wall(neighbor, (direction + 2) % 4));
                if (maze.has_wall(cell, direction)) {
                    CHECK(next == -1);
                } else {
                    CHECK(next == neighbor);
                    CHECK(maze.passage(next, (direction + 2) % 4) == cell);
                    ++passages;
                }
            }
        }
    }
    CHECK(passages == 2 * (maze.size() - 1));

    std::vector<bool> visited(maze.size());
    std::queue<int> queue;
    queue.push(0);
    visited[0] = true;
    int reached = 0;
    while (!queue.empty()) {
        const int cell = queue.front();
        queue.pop();
        ++reached;
        for (int direction = 0; direction < 4; ++direction) {
            const int next = maze.passage(cell, direction);
            if (next < 0 || visited[next]) continue;
            visited[next] = true;
            queue.push(next);
        }
    }
    CHECK(reached == maze.size());

    for (int finish = 0; finish < maze.size(); ++finish) {
        const auto bfs_path = bfs(maze, 0, finish).path;
        const auto astar_path = astar(maze, 0, finish).path;
        check_path(maze, bfs_path, 0, finish);
        check_path(maze, astar_path, 0, finish);
        CHECK(bfs_path.size() == astar_path.size());
    }
}

void test_generation() {
    for (const auto generator : generators) {
        for (const auto size : dimensions) {
            Maze maze(size.row, size.col);
            std::mt19937 random(42);
            generator(maze, random);
            check_generated_maze(maze);
        }
    }
}

void test_search() {
    Maze maze(2, 2);
    for (const auto search : searches) {
        CHECK(search(maze, 0, 1).path.empty());
        const auto same = search(maze, 0, 0);
        CHECK(same.path == std::vector<int>{0});
        CHECK(same.expanded == std::vector<int>{0});
    }

    maze.open(0, 1, 1);
    maze.open(0, 2, 2);
    maze.open(2, 1, 3);
    maze.open(3, 0, 1);
    const std::vector<int> shortest{0, 1};
    const std::vector<int> reverse{1, 0};
    for (const auto search : searches) {
        const auto forward = search(maze, 0, 1).path;
        CHECK(forward == shortest);
        check_path(maze, forward, 0, 1);
        CHECK(search(maze, 1, 0).path == reverse);
    }
}

void test_determinism() {
    for (const auto generator : generators) {
        for (const auto size : dimensions) {
            Maze first(size.row, size.col);
            Maze second(size.row, size.col);
            std::mt19937 first_random(42);
            std::mt19937 second_random(42);
            generator(first, first_random);
            generator(second, second_random);
            for (int cell = 0; cell < first.size(); ++cell) {
                for (int direction = 0; direction < 4; ++direction) {
                    CHECK(first.has_wall(cell, direction) ==
                          second.has_wall(cell, direction));
                }
            }
        }
    }
}
}

int main(int argc, char* argv[]) {
    const std::string group = argc == 2 ? argv[1] : "all";
    if (argc > 2 || (group != "all" && group != "generation" &&
        group != "search" && group != "determinism")) {
        std::cerr << "Usage: maze_tests [generation|search|determinism]\n";
        return EXIT_FAILURE;
    }
    if (group == "all" || group == "generation") test_generation();
    if (group == "all" || group == "search") test_search();
    if (group == "all" || group == "determinism") test_determinism();
    std::cout << "Maze tests passed: " << group << '\n';
    return EXIT_SUCCESS;
}
