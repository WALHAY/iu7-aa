#include "../inc/graph.hpp"
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <istream>

Graph::Graph() {}

Graph::Graph(std::string &filename) { loadGraph(filename); }

Graph::Graph(std::string &&filename) : Graph(filename) {}

Graph::Graph(size_t nodes, size_t edgesPerNode) {
  for (size_t node = 0; node < nodes; ++node) {
    for (size_t i = 0; i < edgesPerNode; ++i) {
      addEdge(node, std::rand() % nodes);
    }
  }
}

Graph::~Graph() {}

void Graph::addEdge(size_t from, size_t to) {
  if (this->graph.find(from) == this->graph.end()) {
    this->graph.emplace(from, std::vector<size_t>());
  }
  this->graph.at(from).push_back(to);
}

const std::vector<size_t> &Graph::getMoves(size_t node) {
  auto it = this->graph.find(node);
  if (it == this->graph.end())
    it = this->graph.emplace(node, std::vector<size_t>()).first;

  return it->second;
}

void Graph::loadGraph(std::string &filename) {
  this->graph.clear();

  std::ifstream file(filename);

  size_t from, to;
  std::string arrow;
  while (file >> from >> arrow >> to) {
    if (arrow != "->")
      continue;

    addEdge(from, to);
  }
}
