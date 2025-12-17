#pragma once

#include "graph.hpp"
#include <list>
#include <vector>

class TSP {
private:
  struct Route {
    std::list<size_t> path;
    float distance;
  };

  const Graph &graph;
  std::vector<Route> allRoutes;

  void exploreRoutes(size_t current, size_t totalCities,
                     std::list<size_t> visited, float cost, float &bestSoFar);

public:
  TSP(const Graph &graph);

  Route bonVoyage();
};
