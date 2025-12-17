
#include "aco.hpp"
#include "graph.hpp"
#include "tsp.hpp"
#include <gtest/gtest.h>

TEST(ACO_TEST, FIRST) {
  Graph graph("./data/graph_9.dot");
  ACO aco(graph);

  auto path = aco.solve();
  double pathDist = aco.getPathCost(path);
  ASSERT_DOUBLE_EQ(pathDist, 539.0f);
}

TEST(TSP_TEST, FIRST) {
  Graph graph("./data/graph_9.dot");
  TSP tsp(graph);

  auto path = tsp.bonVoyage();
  ASSERT_DOUBLE_EQ(path.distance, 539.0f);
}
