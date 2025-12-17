#pragma once

#include "graph.hpp"

std::vector<std::vector<size_t>> dispatchFindPaths(Graph &graph, size_t start,
                                                   size_t end, size_t maxSteps,
                                                   size_t threadCount);
