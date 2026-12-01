#include "generation.h"

#include <algorithm>
#include <numeric>
#include <vector>

void generate_kruskal(Maze& maze, std::mt19937& random) {
    struct Edge { int from; int direction; int to; };
    std::vector<Edge> edges;
    edges.reserve(static_cast<std::size_t>(maze.size()) * 2);
    for (int id = 0; id < maze.size(); ++id) {
        for (int direction : {1, 2}) {
            const int next = maze.neighbor(id, direction);
            if (next >= 0) edges.push_back({id, direction, next});
        }
    }
    std::shuffle(edges.begin(), edges.end(), random);

    std::vector<int> parent(maze.size());
    std::vector<int> rank(maze.size());
    std::iota(parent.begin(), parent.end(), 0);
    const auto root = [&parent](int id) {
        while (id != parent[id]) {
            parent[id] = parent[parent[id]];
            id = parent[id];
        }
        return id;
    };
    int opened = 0;
    for (const auto& edge : edges) {
        int a = root(edge.from);
        int b = root(edge.to);
        if (a == b) continue;
        if (rank[a] < rank[b]) std::swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b]) ++rank[a];
        maze.open(edge.from, edge.direction, edge.to);
        if (++opened == maze.size() - 1) break;
    }
}
