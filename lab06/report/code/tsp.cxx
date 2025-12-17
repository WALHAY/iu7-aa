#include "tsp.hpp"
#include <algorithm>
#include <limits>

TSP::TSP(const Graph &graph) : graph(graph) {}

void TSP::exploreRoutes(size_t current, size_t totalCities,
                        std::list<size_t> visited, float cost, float &best) {
  visited.push_back(current);

  if (cost > best) {
    return;
  }

  if (visited.size() == totalCities) {
    allRoutes.push_back({visited, cost});
    if (cost < best) {
      best = cost;
    }
    return;
  }

  const auto &neighbors = graph.getNeighbors(current);
  for (const auto &[neighbor, distance] : neighbors) {
    if (std::find(visited.begin(), visited.end(), neighbor) == visited.end()) {
      exploreRoutes(neighbor, totalCities, visited, cost + distance, best);
    }
  }
}

TSP::Route TSP::bonVoyage() {
  auto cities = graph.getAllCities();
  allRoutes.clear();

  float bestCost = std::numeric_limits<float>::max();

  for (size_t startCity : cities) {
    exploreRoutes(startCity, cities.size(), {}, 0.0f, bestCost);
  }

  if (allRoutes.empty()) {
    return {std::list<size_t>(), std::numeric_limits<float>::max()};
  }

  auto bestRoute = std::min_element(
      allRoutes.begin(), allRoutes.end(),
      [](const Route &a, const Route &b) { return a.distance < b.distance; });

  return *bestRoute;
}
