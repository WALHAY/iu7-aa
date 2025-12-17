#pragma once

#include <map>
#include <string>
#include <vector>

class Graph {
public:
  Graph();
  Graph(std::string &filename);
  Graph(std::string &&filename);
  Graph(size_t nodes, size_t edges_per_node);

  void addEdge(size_t from, size_t to);

  const std::vector<size_t> &getMoves(size_t node);

  void loadGraph(std::string &filename);

  Graph(Graph &&) = default;
  Graph(const Graph &) = default;

  Graph &operator=(Graph &&) = default;
  Graph &operator=(const Graph &) = default;

  ~Graph();

private:
  std::map<size_t, std::vector<size_t>> graph;
};
