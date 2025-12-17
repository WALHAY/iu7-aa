#include "aco.hpp"
#include "graph.hpp"
#include "tsp.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

double deviation(double actual, double reference) {
  return std::abs(actual - reference) / reference * 100.0;
}

double minVal(const std::vector<double> &v) {
  if (v.empty())
    return 0.0;
  return *std::min_element(v.begin(), v.end());
}

double median(std::vector<double> v) {
  if (v.empty())
    return 0.0;
  std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
  return v[v.size() / 2];
}

double mean(const std::vector<double> &v) {
  if (v.empty())
    return 0.0;
  return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
}

double maxVal(const std::vector<double> &v) {
  if (v.empty())
    return 0.0;
  return *std::max_element(v.begin(), v.end());
}

double stdDev(const std::vector<double> &v) {
  if (v.empty())
    return 0.0;
  double m = mean(v);
  double sumSq =
      std::accumulate(v.begin(), v.end(), 0.0, [m](double sum, double x) {
        return sum + (x - m) * (x - m);
      });
  return std::sqrt(sumSq / v.size());
}

int main() {
  std::cout << "ACO Parameterization" << std::endl;

  std::vector<std::pair<std::string, Graph>> graphs;
  graphs.push_back({"1", Graph("graph_9.dot")});
  graphs.push_back({"2", Graph("graph_10.dot")});
  graphs.push_back({"3", Graph("graph_11.dot")});

  if (graphs.empty()) {
    std::cerr << "Add graphs!" << std::endl;
    return 1;
  }

  std::vector<double> alphas = {0.1, 0.3, 0.5, 0.7, 0.9};
  std::vector<double> rhos = {0.1, 0.3, 0.5, 0.7, 0.9};
  std::vector<int> iterations = {200, 400, 600, 800, 1000};

  const int M = 10;
  const int ANTS = 100;

  std::cout << "Computing reference lengths..." << std::endl;
  std::vector<double> refs;

  for (const auto &[name, graph] : graphs) {
    double best = std::numeric_limits<double>::max();
    TSP tsp(graph);
    auto path = tsp.bonVoyage();
    best = std::min(best, static_cast<double>(path.distance));
    refs.push_back(best);
    std::cout << " " << name << ": " << std::fixed << std::setprecision(2)
              << best << std::endl;
  }

  std::ofstream csv("results.csv");
  csv << "alpha,beta,rho,iterations";

  for (const auto &[name, _] : graphs) {
    csv << "," << name << "_min," << name << "_mean," << name << "_median,"
        << name << "_stddev," << name << "_max";
  }
  csv << "\n";

  std::cout << "\nParametrization with varying alpha, rho and iterations..."
            << std::endl;

  int total = alphas.size() * rhos.size() * iterations.size();
  int cnt = 0;

  for (double alpha : alphas) {
    for (double rho : rhos) {
      for (int iter : iterations) {
        double beta = 1.0 - alpha;

        cnt++;
        std::cout << "\r[" << cnt << "/" << total << "]" << std::flush;

        csv << std::fixed << std::setprecision(2) << alpha << "," << beta << ","
            << rho << "," << iter;

        for (size_t i = 0; i < graphs.size(); i++) {
          const auto &[name, graph] = graphs[i];
          std::vector<double> devs;

          for (int run = 0; run < M; run++) {
            double weight = std::pow(alpha, 2) * std::exp(-rho);
            double normFactor = std::sqrt(1.0 + weight);

            ACO aco(graph, ANTS, iter);
            aco.setParameters(ANTS, alpha, rho);
            auto path = aco.solve();
            double cost = aco.getPathCost(path);

            devs.push_back(deviation(cost, refs[i]));
          }

          csv << "," << std::setprecision(2) << minVal(devs) << ","
              << mean(devs) << "," << median(devs) << "," << stdDev(devs) << ","
              << maxVal(devs);
        }

        csv << "\n";
      }
    }
  }

  csv.close();
  std::cout << "\n\nDone! Results in: results.csv" << std::endl;

  return 0;
}
