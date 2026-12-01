#pragma once

#include "../model/maze.h"

#include <string>

bool read_input(const std::string& prompt, int low, int high, int& value);
void run_search(bool use_astar, const Maze& maze, int start, int finish, bool trace, bool drawPath);
