
#include "algo.hpp"
#include "graph.hpp"
#include "parallel_algo.hpp"
#include <gtest/gtest.h>

TEST(CommonGraphTest, AllPaths) {
  Graph graph;
  graph.addEdge(0, 1);
  graph.addEdge(1, 2);
  graph.addEdge(1, 3);
  graph.addEdge(2, 4);
  graph.addEdge(3, 4);

  auto paths = findAllPaths(graph, 0, 4, 5);

  ASSERT_EQ(paths.size(), 2);
}

TEST(ParallelGraphTest, AllPaths) {
  Graph graph;
  graph.addEdge(0, 1);
  graph.addEdge(1, 2);
  graph.addEdge(1, 3);
  graph.addEdge(2, 4);
  graph.addEdge(3, 4);

  auto paths = dispatchFindPaths(graph, 0, 4, 5, 8);

  ASSERT_EQ(paths.size(), 2);
}

TEST(CommonGraphTest, NoPaths) {
  Graph graph;
  graph.addEdge(0, 1);
  graph.addEdge(1, 2);
  graph.addEdge(1, 3);
  graph.addEdge(2, 4);
  graph.addEdge(3, 4);

  auto paths = findAllPaths(graph, 0, 4, 3);

  ASSERT_EQ(paths.size(), 0);
}

TEST(ParallelGraphTest, NoPaths) {
  Graph graph;
  graph.addEdge(0, 1);
  graph.addEdge(1, 2);
  graph.addEdge(1, 3);
  graph.addEdge(2, 4);
  graph.addEdge(3, 4);

  auto paths = dispatchFindPaths(graph, 0, 4, 3, 8);

  ASSERT_EQ(paths.size(), 0);
}
