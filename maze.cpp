#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Point {
    int row;
    int col;
};

constexpr std::array<Point, 4> directions{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};

struct Cell {
    std::array<bool, 4> walls{{true, true, true, true}};
};

class Maze {
public:
    Maze(int rows, int cols) : rows_(rows), cols_(cols), cells_(rows * cols) {}

    int size() const { return static_cast<int>(cells_.size()); }
    int id(Point p) const { return p.row * cols_ + p.col; }
    Point point(int id) const { return {id / cols_, id % cols_}; }

    int neighbor(int id, int direction) const {
        const auto p = point(id);
        const auto delta = directions[direction];
        const Point next{p.row + delta.row, p.col + delta.col};
        if (next.row < 0 || next.row >= rows_ || next.col < 0 || next.col >= cols_) {
            return -1;
        }
        return this->id(next);
    }

    void open(int id, int direction, int next) {
        cells_[id].walls[direction] = false;
        cells_[next].walls[(direction + 2) % 4] = false;
    }

    int passage(int id, int direction) const {
        return cells_[id].walls[direction] ? -1 : neighbor(id, direction);
    }

    void print(int start, int finish, const std::vector<int>& path = {}) const {
        std::vector<char> marks(size(), ' ');
        for (int id : path) marks[id] = '.';
        marks[start] = 'S';
        marks[finish] = start == finish ? 'B' : 'F';

        for (int row = 0; row < rows_; ++row) {
            for (int col = 0; col < cols_; ++col) {
                std::cout << (cells_[id({row, col})].walls[0] ? "+---" : "+   ");
            }
            std::cout << "+\n";
            for (int col = 0; col < cols_; ++col) {
                const int current = id({row, col});
                std::cout << (cells_[current].walls[3] ? '|' : ' ')
                          << ' ' << marks[current] << ' ';
            }
            std::cout << "|\n";
        }
        for (int col = 0; col < cols_; ++col) std::cout << "+---";
        std::cout << "+\n";
    }

private:
    int rows_;
    int cols_;
    std::vector<Cell> cells_;
};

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

struct SearchResult {
    std::vector<int> path;
    std::vector<int> expanded;
};

std::vector<int> reconstruct(int finish, const std::vector<int>& parent) {
    std::vector<int> path;
    for (int id = finish; id != -1; id = parent[id]) path.push_back(id);
    std::reverse(path.begin(), path.end());
    return path;
}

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
