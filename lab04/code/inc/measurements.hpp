#pragma once

#include <cstddef>
#include <string>

#define MEASURE_START 1
#define MEASURE_END 10

#define MEASUREMENTS 5

#define GRAPH_NODES 3000
#define GRAPH_EDGES 15

double getTimePerExecution(size_t threads, size_t measurements, size_t nodes,
                           size_t edgesPerNode, size_t maxSteps);

void collectData(const std::string &filename);
void collectData(std::string &&filename);
