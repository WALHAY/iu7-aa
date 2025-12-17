#include "graph.hpp"

#include <fstream>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

Graph::Graph() {}

Graph::Graph(std::string &filename) { loadGraph(filename); }

Graph::Graph(std::string &&filename) : Graph(filename) {}

Graph::~Graph() {}

void Graph::addEdge(const std::string &from, const std::string &to,
                    float distance) {
  size_t first = getCityIndex(from);
  size_t second = getCityIndex(to);
  addEdge(first, second, distance);
}

void Graph::addEdge(size_t from, size_t to, float distance) {
  auto first = std::make_pair(to, distance);
  auto second = std::make_pair(from, distance);

  if (!graph.contains(from)) {
    auto vec = {first};
    graph.emplace(from, vec);
  } else {
    graph.at(from).push_back(first);
  }

  if (!graph.contains(to)) {
    auto vec = {second};
    graph.emplace(to, vec);
  } else {
    graph.at(to).push_back(second);
  }
}

std::vector<size_t> Graph::getAllCities() const {
  std::vector<size_t> cities;
  for (const auto &pair : graph) {
    cities.push_back(pair.first);
  }
  return cities;
}

size_t Graph::loadGraph(std::string &filename) {
  lastIndex = 0;
  this->graph.clear();

  std::ifstream file(filename);
  std::string from, to;
  float distance;
  std::string arrow;

  while (file >> from >> arrow >> to >> distance) {
    if (arrow != "->")
      continue;
    addEdge(from, to, distance);
  }

  return 0;
}

const std::vector<std::pair<size_t, float>> &
Graph::getNeighbors(size_t node) const {
  return graph.at(node);
}

const std::string Graph::getCityByIndex(size_t index) const {
  return indexToCity.at(index);
}

size_t Graph::getCityIndex(const std::string &name) {
  auto it = cityToIndex.find(name);
  if (it != cityToIndex.end()) {
    return it->second;
  }

  indexToCity.emplace(lastIndex, name);
  cityToIndex.emplace(name, lastIndex);
  return lastIndex++;
}
