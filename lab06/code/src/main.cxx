#include "aco.hpp"
#include "graph.hpp"
#include "tsp.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>

void printRoute(const Graph &graph, const std::list<size_t> &path,
                float distance, const std::string &methodName) {
  std::cout << "\n" << methodName << std::endl;
  std::cout << "Маршрут: ";

  bool first = true;
  for (auto cityIdx : path) {
    if (!first)
      std::cout << " -> ";
    std::cout << graph.getCityByIndex(cityIdx);
    first = false;
  }

  std::cout << std::endl;
  std::cout << "Общее расстояние: " << std::fixed << std::setprecision(2)
            << distance << " км" << std::endl;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Command usage: tsp <graph name>" << std::endl;
    return 1;
  }

  Graph graph(argv[1]);
  std::cout << "Graph loaded: " << argv[1] << std::endl;

  TSP tsp(graph);
  auto start = std::chrono::high_resolution_clock::now();
  auto tspResult = tsp.bonVoyage();
  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> elapsed = (end - start);

  if (tspResult.distance != std::numeric_limits<float>::max()) {
    printRoute(graph, tspResult.path, tspResult.distance,
               "Результат полного перебора");
  } else {
    std::cout << "TSP не нашёл оптимальный маршрут" << std::endl;
  }
  std::cout << "Время работы алгоритма: " << elapsed.count() << std::endl;

  size_t iters, ants;
  std::cout << "Введите количество итераций: ";
  std::cin >> iters;
  std::cout << "Введите количество муравьев: ";
  std::cin >> ants;

  ACO aco(graph, ants, iters);
  start = std::chrono::high_resolution_clock::now();
  auto acoPath = aco.solve();
  end = std::chrono::high_resolution_clock::now();
  elapsed = (end - start);
  float acoCost = aco.getPathCost(acoPath);

  printRoute(graph, std::list<size_t>(acoPath.begin(), acoPath.end()), acoCost,
             "Результат муравьиного алгоритма");
  std::cout << "Время работы алгоритма: " << elapsed.count() << std::endl;

  return 0;
}
