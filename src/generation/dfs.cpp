#include "generation.h"

#include <array>
#include <vector>

void generate_dfs(Maze& maze, std::mt19937& random) {
    std::vector<bool> visited(maze.size());
    std::vector<int> stack{0};
    visited[0] = true;
    while (!stack.empty()) {
        const int current = stack.back();
        std::array<int, 4> choices{};
        int count = 0;
        for (int direction = 0; direction < 4; ++direction) {
            const int next = maze.neighbor(current, direction);
            if (next >= 0 && !visited[next]) choices[count++] = direction;
        }
        if (count == 0) {
            stack.pop_back();
            continue;
        }
        const int direction = choices[std::uniform_int_distribution<int>(0, count - 1)(random)];
        const int next = maze.neighbor(current, direction);
        maze.open(current, direction, next);
        visited[next] = true;
        stack.push_back(next);
    }
}
