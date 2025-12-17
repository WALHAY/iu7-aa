#include "../inc/measurements.hpp"
#include "algo.hpp"
#include "graph.hpp"
#include "parallel_algo.hpp"
#include <array>
#include <ctime>
#include <fstream>
#include <ios>
#include <iostream>

double getTimePerExecution(size_t threads, size_t measurements, size_t nodes,
                           size_t edgesPerNode, size_t maxSteps) {
  size_t total = 0;
  for (size_t i = 0; i < measurements; ++i) {
    Graph graph(nodes, edgesPerNode);

    std::clock_t start, end;
    if (threads == 0) {
      start = clock();
      findAllPaths(graph, 0, nodes, maxSteps);
      end = clock();
    } else {
      start = clock();
      dispatchFindPaths(graph, 0, nodes, maxSteps, threads);
      end = clock();
    }

    total += end - start;
  }

  return (1000.0f * total / measurements) / CLOCKS_PER_SEC;
}

void appendData(const std::string &filename, size_t threads, double time,
                size_t maxSteps) {
  std::ofstream file(filename, std::ios_base::app);

  file << threads << "," << maxSteps << "," << time << std::endl;
  std::cout << threads << ", " << maxSteps << ", " << time << " ms"
            << std::endl;

  file.close();
}

void collectData(const std::string &filename) {
  std::array<size_t, 8> thread_count = {0, 1, 2, 4, 8, 16, 32, 64};
  for (size_t maxSteps = MEASURE_START; maxSteps < MEASURE_END; ++maxSteps) {
    for (size_t threads : thread_count) {
      double time = getTimePerExecution(threads, MEASUREMENTS, GRAPH_NODES,
                                        GRAPH_EDGES, maxSteps);
      appendData(filename, threads, time, maxSteps);
    }
  }
}

void collectData(std::string &&filename) { collectData(filename); }
