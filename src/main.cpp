#include "console/console.h"
#include "generation/generation.h"

#include <chrono>
#include <iostream>
#include <random>

int main() {
    std::mt19937 random(std::random_device{}());

    std::cout << "Maze Generator and Pathfinding\n";
    for (;;) {
        int generation, rows, cols;
        if (!read_input("\nGenerate: 1 DFS, 2 Kruskal, 0 exit > ", 0, 2, generation) || generation == 0) break;
        if (!read_input("Rows (1-500) > ", 1, 500, rows) ||
            !read_input("Columns (1-500) > ", 1, 500, cols)) break;

        const auto begin = std::chrono::steady_clock::now();
        Maze maze(rows, cols);
        if (generation == 1) generate_dfs(maze, random);
        else generate_kruskal(maze, random);
        const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - begin;
        std::cout << "Generation: " << elapsed.count() << " ms\n";

        int start = 0;
        int finish = maze.size() - 1;
        for (;;) {
            const Point from = maze.point(start);
            const Point to = maze.point(finish);
            std::cout << "\nStart (" << from.row + 1 << ", " << from.col + 1 << "), finish ("
                      << to.row + 1 << ", " << to.col + 1 << ")\n";
            int action;
            if (!read_input("1 Show maze, 2 Set endpoints, 3 A*, 4 BFS, 5 Compare, 6 New maze, 0 Exit > ",
                            0, 6, action) || action == 0) return 0;
            if (action == 6) break;
            if (action == 1) {
                maze.print(start, finish);
                continue;
            }
            if (action == 2) {
                int sr, sc, fr, fc;
                if (!read_input("Start row > ", 1, rows, sr) ||
                    !read_input("Start column > ", 1, cols, sc) ||
                    !read_input("Finish row > ", 1, rows, fr) ||
                    !read_input("Finish column > ", 1, cols, fc)) return 0;
                start = maze.id({sr - 1, sc - 1});
                finish = maze.id({fr - 1, fc - 1});
                continue;
            }

            int trace, drawPath;
            if (!read_input("Show search steps? (0 no, 1 yes) > ", 0, 1, trace) ||
                !read_input("Draw path? (0 no, 1 yes) > ", 0, 1, drawPath)) return 0;
            if (action == 3 || action == 5) run_search(true, maze, start, finish, trace, drawPath);
            if (action == 4 || action == 5) run_search(false, maze, start, finish, trace, drawPath && action == 4);
        }
    }
    return 0;
}
