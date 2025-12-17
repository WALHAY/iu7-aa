#include "../inc/algo.hpp"
#include <algorithm>
#include <stack>

std::vector<std::list<size_t>> findAllPaths(Graph &graph, size_t start,
                                            size_t end, size_t maxSteps) {
  std::vector<std::list<size_t>> allPaths;

  std::stack<std::pair<size_t, std::list<size_t>>> stack;
  stack.push({start, {start}});

  while (!stack.empty()) {
    auto [current_node, path] = stack.top();
    stack.pop();

    if (current_node == end) {
      allPaths.push_back(path);
      continue;
    }

    if (path.size() >= maxSteps) {
      continue;
    }

    for (size_t next : graph.getMoves(current_node)) {
      if (next == current_node) {
        continue;
      }

      if (std::find(path.begin(), path.end(), next) != path.end()) {
        continue;
      }

      std::list<size_t> new_path = path;
      new_path.push_back(next);
      stack.push({next, new_path});
    }
  }

  return allPaths;
}
