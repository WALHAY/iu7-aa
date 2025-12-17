#include "aco.hpp"

#include <algorithm>
#include <cmath>
#include <random>

ACO::ACO(const Graph &graph, int numAnts, size_t iterations)
    : graph(graph), numAnts(numAnts), iterations(iterations) {
  cities = graph.getAllCities();
  initializePheromones(cities.size());
}

void ACO::initializePheromones(size_t cities) {
  pheromones.resize(cities, pheromonePerPath / cities);
}

std::vector<size_t> ACO::constructAntPath() {
  size_t n = cities.size();
  std::vector<size_t> path;
  std::vector<bool> visited(n, false);

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(0, n - 1);

  size_t current = cities[dist(gen)];
  path.push_back(current);
  visited[std::find(cities.begin(), cities.end(), current) - cities.begin()] =
      true;

  while (path.size() < n) {
    size_t next = selectNextCity(current, visited);
    if (next == std::numeric_limits<size_t>::max()) {
      for (size_t i = 0; i < n; ++i) {
        if (!visited[i]) {
          next = cities[i];
          break;
        }
      }
    }
    if (next == std::numeric_limits<size_t>::max())
      break;

    path.push_back(next);
    size_t idx = std::find(cities.begin(), cities.end(), next) - cities.begin();
    visited[idx] = true;
    current = next;
  }

  return path;
}

size_t ACO::selectNextCity(size_t current, const std::vector<bool> &visited) {
  std::vector<double> probabilities;
  std::vector<size_t> candidates;

  const auto &neighbors = graph.getNeighbors(current);

  for (const auto &[neighborIdx, distance] : neighbors) {
    size_t idx =
        std::find(cities.begin(), cities.end(), neighborIdx) - cities.begin();
    if (idx < cities.size() && !visited[idx]) {
      double pheromone = std::pow(pheromones[idx], alpha);
      double heuristic = std::pow(1.0 / distance, beta);
      probabilities.push_back(pheromone * heuristic);
      candidates.push_back(neighborIdx);
    }
  }

  if (candidates.empty()) {
    return std::numeric_limits<size_t>::max();
  }

  std::random_device rd;
  std::mt19937 gen(rd());
  std::discrete_distribution<> selection(probabilities.begin(),
                                         probabilities.end());
  return candidates[selection(gen)];
}

float ACO::calculatePathCost(const std::vector<size_t> &path) const {
  float cost = 0.0f;
  for (size_t i = 0; i < path.size() - 1; ++i) {
    const auto &neighbors = graph.getNeighbors(path[i]);
    for (const auto &[nextCity, distance] : neighbors) {
      if (nextCity == path[i + 1]) {
        cost += distance;
        break;
      }
    }
  }
  return cost;
}

void ACO::evaporatePheromones() {
  for (auto city : cities) {
    pheromones[city] *= (1.0 - rho);
    pheromones[city] = pheromones[city];
  }
}

void ACO::depositPheromones(const std::vector<std::vector<size_t>> &paths,
                            const std::vector<float> &costs) {
  for (size_t ant = 0; ant < paths.size(); ++ant) {
    double deposit = pheromonePerPath / costs[ant];
    const auto &path = paths[ant];
    for (auto city : path) {
      pheromones[city] += deposit;
    }
  }
}

std::vector<size_t> ACO::solve() {
  std::vector<size_t> bestPath;
  float bestCost = std::numeric_limits<float>::max();

  for (size_t iteration = 0; iteration < iterations; ++iteration) {
    std::vector<std::vector<size_t>> antPaths(numAnts);
    std::vector<float> pathCosts(numAnts);

    for (int ant = 0; ant < numAnts; ++ant) {
      antPaths[ant] = constructAntPath();
      pathCosts[ant] = calculatePathCost(antPaths[ant]);

      if (pathCosts[ant] < bestCost && antPaths[ant].size() == cities.size()) {
        bestCost = pathCosts[ant];
        bestPath = antPaths[ant];
      }
    }
    evaporatePheromones();
    depositPheromones(antPaths, pathCosts);
  }

  return bestPath;
}

float ACO::getPathCost(const std::vector<size_t> &path) const {
  return calculatePathCost(path);
}

void ACO::setParameters(int ants, double alpha, double rho) {
  this->numAnts = ants;
  this->alpha = alpha;
  this->beta = 1.0 - alpha;
  this->rho = rho;
  initializePheromones(cities.size());
}
