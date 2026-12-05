#pragma once

#include "../model/maze.h"

#include <random>

void generate_dfs(Maze& maze, std::mt19937& random);
void generate_kruskal(Maze& maze, std::mt19937& random);
