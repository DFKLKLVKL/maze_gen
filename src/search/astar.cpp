#include "search.h"
#include "path.h"

#include <cstdlib>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

SearchResult astar(const Maze& maze, int start, int finish) {
    SearchResult result;
    const Point target = maze.point(finish);
    const auto heuristic = [&](int id) {
        const auto p = maze.point(id);
        return std::abs(p.row - target.row) + std::abs(p.col - target.col);
    };
    // The queue takes the cell with the smallest cost + heuristic.
    using Entry = std::pair<int, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
    std::vector<int> distance(maze.size(), std::numeric_limits<int>::max());
    std::vector<int> parent(maze.size(), -1);
    distance[start] = 0;
    queue.emplace(heuristic(start), start);
    std::vector<bool> expanded(maze.size());

    while (!queue.empty()) {
        const int current = queue.top().second;
        queue.pop();
        if (expanded[current]) continue;
        expanded[current] = true;
        result.expanded.push_back(current);
        if (current == finish) {
            result.path = reconstruct(finish, parent);
            break;
        }
        for (int direction = 0; direction < 4; ++direction) {
            const int next = maze.passage(current, direction);
            const int candidate = distance[current] + 1;
            if (next < 0 || candidate >= distance[next]) continue;
            distance[next] = candidate;
            parent[next] = current;
            queue.emplace(candidate + heuristic(next), next);
        }
    }
    return result;
}
