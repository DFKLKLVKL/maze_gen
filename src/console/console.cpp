#include "console.h"
#include "../search/search.h"

#include <chrono>
#include <iostream>
#include <sstream>

bool read_input(const std::string& prompt, int low, int high, int& value) {
    std::string line;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::istringstream input(line);
        char extra;
        if (input >> value && !(input >> extra) && value >= low && value <= high) return true;
        std::cout << "Enter one integer from " << low << " to " << high << ".\n";
    }
    return false;
}

void run_search(bool use_astar, const Maze& maze,
                int start, int finish, bool trace, bool drawPath) {
    const auto begin = std::chrono::steady_clock::now();
    const auto result = use_astar ? astar(maze, start, finish) : bfs(maze, start, finish);
    const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - begin;
    std::cout << (use_astar ? "A*" : "BFS") << " | " << elapsed.count()
              << " ms | cells expanded: " << result.expanded.size();
    if (result.path.empty()) {
        std::cout << " | no path\n";
    } else {
        std::cout << " | path length: " << result.path.size() - 1 << " moves\n";
    }
    if (trace) {
        for (std::size_t step = 0; step < result.expanded.size(); ++step) {
            const auto p = maze.point(result.expanded[step]);
            std::cout << step + 1 << ". (" << p.row + 1 << ", " << p.col + 1 << ")\n";
        }
    }
    if (drawPath && !result.path.empty()) maze.print(start, finish, result.path);
}
