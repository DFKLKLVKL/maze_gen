#include "path.h"

#include <algorithm>

std::vector<int> reconstruct(int finish, const std::vector<int>& parent) {
    std::vector<int> path;
    for (int id = finish; id != -1; id = parent[id]) path.push_back(id);
    std::reverse(path.begin(), path.end());
    return path;
}
