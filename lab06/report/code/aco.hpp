#pragma once

#include "graph.hpp"

#include <vector>

class ACO {
private:
  int numAnts = 100;
  double alpha = 1.0;
  double beta = 2.0;
  double rho = 0.5;
  double pheromonePerPath = 100.0f;

  const Graph &graph;
  std::vector<double> pheromones;

  void initializePheromones(size_t numCities);
  std::vector<size_t> constructAntPath();
  size_t selectNextCity(size_t current, const std::vector<bool> &visited);
  float calculatePathCost(const std::vector<size_t> &path) const;
  void evaporatePheromones();
  void depositPheromones(const std::vector<std::vector<size_t>> &paths,
                         const std::vector<float> &costs);

public:
  ACO(const Graph &graph, int numAnts = 100, size_t iterations = 100);
  std::vector<size_t> solve();
  float getPathCost(const std::vector<size_t> &path) const;
  void setParameters(int ants, double alpha, double rho);

private:
  size_t iterations;
  std::vector<size_t> cities;
};
