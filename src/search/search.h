#pragma once

#include "../model/maze.h"

#include <vector>

struct SearchResult {
    std::vector<int> path;
    std::vector<int> expanded;
};

SearchResult bfs(const Maze& maze, int start, int finish);
SearchResult astar(const Maze& maze, int start, int finish);
