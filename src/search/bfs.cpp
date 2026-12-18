#include "search.h"
#include "path.h"

#include <queue>
#include <vector>

SearchResult bfs(const Maze& maze, int start, int finish) {
    SearchResult result;
    std::vector<int> parent(maze.size(), -1);
    std::vector<bool> seen(maze.size());
    std::queue<int> queue;
    queue.push(start);
    seen[start] = true;

    while (!queue.empty()) {
        const int current = queue.front();
        queue.pop();
        result.expanded.push_back(current);
        if (current == finish) {
            result.path = reconstruct(finish, parent);
            break;
        }
        for (int direction = 0; direction < 4; ++direction) {
            const int next = maze.passage(current, direction);
            if (next < 0 || seen[next]) continue;
            seen[next] = true;
            parent[next] = current;
            queue.push(next);
        }
    }
    return result;
}
