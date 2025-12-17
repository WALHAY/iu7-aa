#pragma once

#include <map>
#include <string>
#include <vector>

class Graph {
public:
  Graph();
  Graph(std::string &filename);
  Graph(std::string &&filename);
  void addEdge(const std::string &from, const std::string &to, float distance);
  std::vector<size_t> getAllCities() const;
  const std::vector<std::pair<size_t, float>> &getNeighbors(size_t node) const;
  const std::string getCityByIndex(size_t index) const;
  size_t loadGraph(std::string &filename);

  Graph(Graph &&) = default;
  Graph(const Graph &) = default;
  Graph &operator=(Graph &&) = default;
  Graph &operator=(const Graph &) = default;
  ~Graph();

private:
  size_t lastIndex = 0;
  size_t getCityIndex(const std::string &name);
  void addEdge(size_t from, size_t to, float distance);
  std::map<size_t, std::vector<std::pair<size_t, float>>> graph;
  std::map<std::string, size_t> cityToIndex;
  std::map<size_t, std::string> indexToCity;
};
